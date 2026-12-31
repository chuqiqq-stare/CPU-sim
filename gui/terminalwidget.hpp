#pragma once

#include <QPlainTextEdit>

class QMainWindow;

class TerminalView : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit TerminalView(QWidget *parent = nullptr);

    // 追加程序输出（线程安全调用请放在主线程）
    void appendOutput(const QString &text);

signals:
    // 用户按下回车，提交一行输入
    void lineEntered(const QString &line);

protected:
    void keyPressEvent(QKeyEvent *e) override;
    void inputMethodEvent(QInputMethodEvent *e) override;
    void insertFromMimeData(const QMimeData *src) override;

private:
    void ensureCursorInInput();
    QString currentInput() const;
    void moveCursorToEnd();

    int m_inputStart = 0;   // 输入锚点：文档中位置，输入只能在其之后
};

void setupBackend(QMainWindow *window, TerminalView *terminal);