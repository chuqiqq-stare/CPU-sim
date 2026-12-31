#include "terminalwidget.hpp"
#include <QKeyEvent>
#include <QInputMethodEvent>
#include <QMimeData>
#include <QTextCursor>
#include <QScrollBar>
#include <QFontDatabase>
#include <QProcess>
#include <QDir>
#include <QFileInfo>
#include <QMainWindow>
#include <QCoreApplication>

TerminalView::TerminalView(QWidget *parent)
    : QPlainTextEdit(parent)
{
    setUndoRedoEnabled(false);                 // 禁止撤销，避免删到输出区
    setLineWrapMode(QPlainTextEdit::NoWrap);
    setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    setCursorWidth(2);

    // 空文档：characterCount() == 1，末尾位置为 0
    m_inputStart = 0;
}

void TerminalView::appendOutput(const QString &text)
{
    if (text.isEmpty()) return;

    // Windows 文本模式可能产生 \r\n，统一成 \n 显示
    QString t = text;
    t.replace("\r\n", "\n");
    t.replace('\r', '\n');

    // 输出插在锚点之前，用户正在输入的内容保持在最后
    QTextCursor c(document());
    c.setPosition(qBound(0, m_inputStart, document()->characterCount() - 1));
    c.insertText(t);
    m_inputStart += t.length();

    moveCursorToEnd();
    ensureCursorVisible();
    verticalScrollBar()->setValue(verticalScrollBar()->maximum());
}

void TerminalView::moveCursorToEnd()
{
    QTextCursor c = textCursor();
    c.movePosition(QTextCursor::End);
    setTextCursor(c);
}

void TerminalView::ensureCursorInInput()
{
    QTextCursor c = textCursor();
    bool selectionBefore = c.hasSelection() && c.selectionStart() < m_inputStart;
    if (c.position() < m_inputStart || selectionBefore) {
        c.clearSelection();
        c.movePosition(QTextCursor::End);
        setTextCursor(c);
    }
}

QString TerminalView::currentInput() const
{
    QTextCursor c(document());
    c.setPosition(qBound(0, m_inputStart, document()->characterCount() - 1));
    c.setPosition(document()->characterCount() - 1, QTextCursor::KeepAnchor);
    QString s = c.selectedText();
    s.replace(QChar::ParagraphSeparator, QLatin1Char('\n'));
    return s;
}

void TerminalView::keyPressEvent(QKeyEvent *e)
{
    const int key = e->key();
    const Qt::KeyboardModifiers mods = e->modifiers();

    // ---- Ctrl 组合键：允许复制、全选、粘贴，屏蔽撤销等 ----
    if (mods & Qt::ControlModifier) {
        if (key == Qt::Key_C || key == Qt::Key_A || key == Qt::Key_Insert) {
            QPlainTextEdit::keyPressEvent(e);
            return;
        }
        if (key == Qt::Key_V) {
            ensureCursorInInput();
            QPlainTextEdit::keyPressEvent(e);   // 会走 insertFromMimeData
            return;
        }
        return; // 屏蔽 Ctrl+Z / Ctrl+Y 等
    }

    // 选区跨到锚点之前：清除选择并回到末尾
    {
        QTextCursor c = textCursor();
        if (c.hasSelection() && c.selectionStart() < m_inputStart) {
            c.clearSelection();
            c.movePosition(QTextCursor::End);
            setTextCursor(c);
        }
    }

    // ---- 回车提交 ----
    if (key == Qt::Key_Return || key == Qt::Key_Enter) {
        QString line = currentInput();
        moveCursorToEnd();
        insertPlainText("\n");                  // 回显换行
        m_inputStart = document()->characterCount() - 1;
        emit lineEntered(line);
        return;
    }

    // ---- 退格：不能越过锚点 ----
    if (key == Qt::Key_Backspace) {
        QTextCursor c = textCursor();
        if (!c.hasSelection() && c.position() <= m_inputStart) return;
        QPlainTextEdit::keyPressEvent(e);
        return;
    }

    // ---- Delete：不能越过锚点 ----
    if (key == Qt::Key_Delete) {
        QTextCursor c = textCursor();
        if (!c.hasSelection() && c.position() < m_inputStart) return;
        QPlainTextEdit::keyPressEvent(e);
        return;
    }

    // ---- 左方向键：不能越过锚点 ----
    if (key == Qt::Key_Left && !(mods & Qt::ShiftModifier)) {
        QTextCursor c = textCursor();
        if (!c.hasSelection() && c.position() <= m_inputStart) return;
        QPlainTextEdit::keyPressEvent(e);
        return;
    }

    // ---- Home 跳到输入区开头 ----
    if (key == Qt::Key_Home) {
        QTextCursor c = textCursor();
        c.setPosition(qBound(0, m_inputStart, document()->characterCount() - 1));
        setTextCursor(c);
        return;
    }

    // 上下键、Tab 直接忽略
    if (key == Qt::Key_Up || key == Qt::Key_Down || key == Qt::Key_Tab) return;

    // ---- 其他可打印字符 ----
    ensureCursorInInput();
    QPlainTextEdit::keyPressEvent(e);
}

void TerminalView::inputMethodEvent(QInputMethodEvent *e)
{
    // 中文输入法事件不走 keyPressEvent，这里保证光标在输入区
    ensureCursorInInput();
    QPlainTextEdit::inputMethodEvent(e);
}

void TerminalView::insertFromMimeData(const QMimeData *src)
{
    if (!src->hasText()) return;

    // 输入行保持单行：换行替换为空格
    QString text = src->text();
    text.replace("\r\n", " ");
    text.replace('\r', ' ');
    text.replace('\n', ' ');

    ensureCursorInInput();
    QTextCursor c = textCursor();
    c.insertText(text);
    setTextCursor(c);
}



// 假设 term 是你的 TerminalView*
void setupBackend(QMainWindow *win, TerminalView *term)
{
    auto *proc = new QProcess(win);                 // 必须挂在 win 下，防止提前销毁
    proc->setProcessChannelMode(QProcess::MergedChannels); // cout + cerr 合并
    proc->setInputChannelMode(QProcess::ManagedInputChannel);

    // 1) 后端有输出就立刻显示
    QObject::connect(proc, &QProcess::readyRead, term, [proc, term]() {
        QByteArray data = proc->readAll();          // MergedChannels 下用 readAll 最稳
        if (!data.isEmpty()) {
            term->appendOutput(QString::fromUtf8(data));
        }
    });

    // 2) 用户回车 -> 发给后端 stdin
    QObject::connect(term, &TerminalView::lineEntered, proc, [proc, term](const QString &line) {
        if (proc->state() != QProcess::Running) {
            term->appendOutput(QString("\n[backend 未运行，无法发送: %1]\n").arg(line));
            return;
        }
        QByteArray bytes = line.toUtf8();
        bytes.append('\n');                         // 纯管道写 \n
        qint64 n = proc->write(bytes);
        if (n <= 0) {
            term->appendOutput(QString("\n[写入后端失败: %1]\n").arg(proc->errorString()));
        }
    });

    // 3) 启动/报错/退出全部打到界面上，不再静默
    QObject::connect(proc, &QProcess::started, term, [term]() {
        term->appendOutput("[backend started]\n");
    });
    QObject::connect(proc, &QProcess::errorOccurred, term,
                     [proc, term](QProcess::ProcessError e) {
        term->appendOutput(QString("\n[backend error %1: %2]\n")
                               .arg(int(e)).arg(proc->errorString()));
    });
    QObject::connect(proc,
                     QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                     term, [proc, term](int code, QProcess::ExitStatus st) {
        QByteArray tail = proc->readAll();          // 兜底读取尾部输出
        if (!tail.isEmpty())
            term->appendOutput(QString::fromUtf8(tail));
        term->appendOutput(QString("\n[backend exited code=%1 status=%2]\n")
                               .arg(code).arg(int(st)));
    });

    // 后端由 CMake 与 GUI 一起构建，并复制到 GUI 可执行文件旁边。
    const QString program = QDir(QCoreApplication::applicationDirPath())
                                .filePath(QStringLiteral("cpu-sim.exe"));
    const QString workDir = QFileInfo(program).absolutePath();
    proc->setWorkingDirectory(workDir);

    if (!QFileInfo::exists(program)) {
        term->appendOutput(QString("[后端不存在: %1]\n").arg(program));
        return;
    }

    proc->start(program);
}