#include "MainWindow.hpp"

#include "BackendAdapter.hpp"

#include <QCloseEvent>
#include <QCoreApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QSpinBox>
#include <QTextCursor>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      backend_(new BackendAdapter(this)),
      statusLabel_(new QLabel(this)),
      taskNameEdit_(new QLineEdit(this)),
      durationSpin_(new QSpinBox(this)),
      prioritySpin_(new QSpinBox(this)),
      randomCountSpin_(new QSpinBox(this)),
      startButton_(new QPushButton(this)),
      manualModeButton_(new QPushButton(this)),
      randomTestButton_(new QPushButton(this)),
      addTaskButton_(new QPushButton(this)),
      idleSliceButton_(new QPushButton(this)),
      finishInputButton_(new QPushButton(this)),
      closeBackendButton_(new QPushButton(this)),
      outputView_(new QPlainTextEdit(this)) {
    setWindowTitle(QStringLiteral("CPU 调度模拟器"));
    resize(920, 680);
    setMinimumSize(720, 520);

    auto* central = new QWidget(this);
    auto* page = new QVBoxLayout(central);
    page->setContentsMargins(28, 24, 28, 24);
    page->setSpacing(18);

    auto* title = new QLabel(QStringLiteral("CPU 调度模拟器"), central);
    title->setObjectName(QStringLiteral("pageTitle"));
    auto* subtitle = new QLabel(
        QStringLiteral("单核 · 非抢占式优先级调度 · Qt 前端连接现有控制台后端"), central);
    subtitle->setObjectName(QStringLiteral("subtitle"));

    auto* headerLayout = new QHBoxLayout;
    auto* titleLayout = new QVBoxLayout;
    titleLayout->addWidget(title);
    titleLayout->addWidget(subtitle);
    headerLayout->addLayout(titleLayout);
    headerLayout->addStretch();
    statusLabel_->setText(QStringLiteral("后端未启动"));
    statusLabel_->setObjectName(QStringLiteral("statusBadge"));
    headerLayout->addWidget(statusLabel_, 0, Qt::AlignVCenter);
    page->addLayout(headerLayout);

    auto* backendCard = new QFrame(central);
    backendCard->setObjectName(QStringLiteral("card"));
    auto* backendLayout = new QHBoxLayout(backendCard);
    auto* backendDescription = new QLabel(
        QStringLiteral("后端进程\n启动控制台模拟器，并通过标准输入发送命令。"), backendCard);
    backendLayout->addWidget(backendDescription);
    backendLayout->addStretch();
    startButton_->setText(QStringLiteral("启动后端"));
    closeBackendButton_->setText(QStringLiteral("关闭后端"));
    backendLayout->addWidget(startButton_);
    backendLayout->addWidget(closeBackendButton_);
    page->addWidget(backendCard);

    auto* modeCard = new QFrame(central);
    modeCard->setObjectName(QStringLiteral("card"));
    auto* modeLayout = new QHBoxLayout(modeCard);
    auto* modeTitle = new QLabel(QStringLiteral("运行模式"), modeCard);
    modeTitle->setObjectName(QStringLiteral("sectionTitle"));
    manualModeButton_->setText(QStringLiteral("指定任务 (t)"));
    randomTestButton_->setText(QStringLiteral("随机测试 (r)"));
    randomCountSpin_->setRange(1, 1000);
    randomCountSpin_->setValue(20);
    modeLayout->addWidget(modeTitle);
    modeLayout->addStretch();
    modeLayout->addWidget(manualModeButton_);
    modeLayout->addWidget(new QLabel(QStringLiteral("随机任务数"), modeCard));
    modeLayout->addWidget(randomCountSpin_);
    modeLayout->addWidget(randomTestButton_);
    page->addWidget(modeCard);

    auto* taskCard = new QFrame(central);
    taskCard->setObjectName(QStringLiteral("card"));
    auto* taskLayout = new QVBoxLayout(taskCard);
    auto* taskTitle = new QLabel(QStringLiteral("指定任务"), taskCard);
    taskTitle->setObjectName(QStringLiteral("sectionTitle"));
    taskLayout->addWidget(taskTitle);

    auto* formLayout = new QHBoxLayout;
    durationSpin_->setRange(1, 100);
    durationSpin_->setValue(7);
    prioritySpin_->setRange(-20, 19);
    prioritySpin_->setValue(0);
    taskNameEdit_->setPlaceholderText(QStringLiteral("名称不能包含空格（后端按 token 读取）"));
    taskNameEdit_->setValidator(new QRegularExpressionValidator(
        QRegularExpression(QStringLiteral("[^\\s]*")), taskNameEdit_));

    auto* durationColumn = new QVBoxLayout;
    durationColumn->addWidget(new QLabel(QStringLiteral("长度（1–100）"), taskCard));
    durationColumn->addWidget(durationSpin_);
    auto* nameColumn = new QVBoxLayout;
    nameColumn->addWidget(new QLabel(QStringLiteral("任务名称"), taskCard));
    nameColumn->addWidget(taskNameEdit_);
    auto* priorityColumn = new QVBoxLayout;
    priorityColumn->addWidget(new QLabel(QStringLiteral("优先级（-20–19）"), taskCard));
    priorityColumn->addWidget(prioritySpin_);
    formLayout->addLayout(durationColumn, 1);
    formLayout->addLayout(nameColumn, 3);
    formLayout->addLayout(priorityColumn, 1);
    taskLayout->addLayout(formLayout);

    auto* taskActions = new QHBoxLayout;
    addTaskButton_->setText(QStringLiteral("添加任务 (1)"));
    idleSliceButton_->setText(QStringLiteral("空闲时间片 (2)"));
    finishInputButton_->setText(QStringLiteral("结束输入并调度 (3)"));
    taskActions->addWidget(addTaskButton_);
    taskActions->addWidget(idleSliceButton_);
    taskActions->addWidget(finishInputButton_);
    taskActions->addStretch();
    taskLayout->addLayout(taskActions);
    page->addWidget(taskCard);

    auto* outputTitle = new QLabel(QStringLiteral("后端输出"), central);
    outputTitle->setObjectName(QStringLiteral("sectionTitle"));
    outputView_->setObjectName(QStringLiteral("outputView"));
    outputView_->setReadOnly(true);
    outputView_->setPlaceholderText(QStringLiteral("启动后端后，运行日志会显示在这里。"));
    page->addWidget(outputTitle);
    page->addWidget(outputView_, 1);
    setCentralWidget(central);

    startButton_->setEnabled(true);
    closeBackendButton_->setEnabled(false);
    setModeControlsEnabled(false);
    setTaskControlsEnabled(false);

    setStyleSheet(QStringLiteral(
        "QMainWindow, QWidget { background: #f3f6fb; color: #172033; }"
        "QLabel#pageTitle { font-size: 26px; font-weight: 700; color: #14213d; }"
        "QLabel#subtitle { color: #667085; font-size: 13px; }"
        "QLabel#sectionTitle { font-size: 16px; font-weight: 650; }"
        "QLabel#statusBadge { background: #e7edf7; color: #344054; "
        "padding: 8px 14px; border-radius: 12px; font-weight: 600; }"
        "QFrame#card { background: white; border: 1px solid #e4e9f2; border-radius: 14px; }"
        "QLineEdit, QSpinBox, QPlainTextEdit { background: white; border: 1px solid #d0d5dd; "
        "border-radius: 8px; padding: 8px; }"
        "QPushButton { background: #315efb; color: white; border: 0; border-radius: 8px; "
        "padding: 10px 15px; font-weight: 600; }"
        "QPushButton:hover { background: #244de0; }"
        "QPushButton:disabled { background: #c8d0df; color: #667085; }"
        "QPlainTextEdit#outputView { font-family: Consolas, monospace; font-size: 12px; }"));

    connect(startButton_, &QPushButton::clicked, this, &MainWindow::startBackend);
    connect(manualModeButton_, &QPushButton::clicked, this, &MainWindow::selectManualMode);
    connect(randomTestButton_, &QPushButton::clicked, this, &MainWindow::runRandomTest);
    connect(addTaskButton_, &QPushButton::clicked, this, &MainWindow::addTask);
    connect(idleSliceButton_, &QPushButton::clicked, this, &MainWindow::sendIdleSlice);
    connect(finishInputButton_, &QPushButton::clicked, this, &MainWindow::finishTaskInput);
    connect(closeBackendButton_, &QPushButton::clicked, this, &MainWindow::closeBackend);
    connect(backend_, &BackendAdapter::standardOutputReceived, this, &MainWindow::appendBackendOutput);
    connect(backend_, &BackendAdapter::standardErrorReceived, this, &MainWindow::appendBackendError);
    connect(backend_, &BackendAdapter::backendStarted, this, &MainWindow::handleBackendStarted);
    connect(backend_, &BackendAdapter::backendFinished, this, &MainWindow::handleBackendFinished);
    connect(backend_, &BackendAdapter::processErrorOccurred, this, &MainWindow::handleBackendError);
}

MainWindow::~MainWindow() {
    backend_->stop();
}

void MainWindow::startBackend() {
    const QString backendPath = QCoreApplication::applicationDirPath() + QStringLiteral("/cpu-sim.exe");
    statusLabel_->setText(QStringLiteral("正在启动后端…"));
    startButton_->setEnabled(false);
    writeLog(QStringLiteral("[前端] 启动后端：%1\n").arg(backendPath));
    backend_->start(backendPath);
}

void MainWindow::selectManualMode() {
    if (!backend_->sendLine(QStringLiteral("t"))) return;
    setModeControlsEnabled(false);
    setTaskControlsEnabled(true);
    statusLabel_->setText(QStringLiteral("指定任务模式"));
    writeLog(QStringLiteral("[前端] 已发送 t，进入指定任务模式。\n"));
}

void MainWindow::runRandomTest() {
    if (!backend_->sendLine(QStringLiteral("r"))
        || !backend_->sendLine(QString::number(randomCountSpin_->value()))) return;
    setModeControlsEnabled(false);
    statusLabel_->setText(QStringLiteral("随机测试运行中"));
    writeLog(QStringLiteral("[前端] 已发送 r，任务数：%1。\n").arg(randomCountSpin_->value()));
}

void MainWindow::addTask() {
    const QString name = taskNameEdit_->text().trimmed();
    if (name.isEmpty() || name.contains(QRegularExpression(QStringLiteral("\\s")))) {
        writeLog(QStringLiteral("[提示] 任务名称不能为空或包含空格。\n"));
        return;
    }
    const bool sent = backend_->sendLine(QStringLiteral("1"))
        && backend_->sendLine(QString::number(durationSpin_->value()))
        && backend_->sendLine(name)
        && backend_->sendLine(QString::number(prioritySpin_->value()));
    if (!sent) return;
    writeLog(QStringLiteral("[前端] 已提交任务：%1，长度 %2，优先级 %3。\n")
              .arg(name).arg(durationSpin_->value()).arg(prioritySpin_->value()));
    taskNameEdit_->clear();
}

void MainWindow::sendIdleSlice() {
    if (backend_->sendLine(QStringLiteral("2"))) writeLog(QStringLiteral("[前端] 已发送空闲时间片命令。\n"));
}

void MainWindow::finishTaskInput() {
    if (!backend_->sendLine(QStringLiteral("3"))) return;
    setTaskControlsEnabled(false);
    statusLabel_->setText(QStringLiteral("任务调度中"));
    writeLog(QStringLiteral("[前端] 已结束任务输入，等待后端调度完成。\n"));
}

void MainWindow::closeBackend() {
    if (!backend_->sendLine(QStringLiteral("close"))) return;
    statusLabel_->setText(QStringLiteral("正在关闭后端…"));
    setModeControlsEnabled(false);
    setTaskControlsEnabled(false);
    writeLog(QStringLiteral("[前端] 已发送 close。\n"));
}

void MainWindow::appendBackendOutput(const QString& text) {
    writeLog(text);
    if (text.contains(QStringLiteral("任务运行结束"))) {
        statusLabel_->setText(QStringLiteral("后端待命：请选择运行模式"));
        setTaskControlsEnabled(false);
        setModeControlsEnabled(true);
    }
}

void MainWindow::appendBackendError(const QString& text) {
    writeLog(QStringLiteral("[后端 stderr] ") + text);
}

void MainWindow::handleBackendStarted() {
    statusLabel_->setText(QStringLiteral("后端待命：请选择运行模式"));
    closeBackendButton_->setEnabled(true);
    setModeControlsEnabled(true);
    writeLog(QStringLiteral("[前端] 后端启动成功。\n"));
}

void MainWindow::handleBackendFinished(int exitCode) {
    statusLabel_->setText(QStringLiteral("后端已退出（代码 %1）").arg(exitCode));
    startButton_->setEnabled(true);
    closeBackendButton_->setEnabled(false);
    setModeControlsEnabled(false);
    setTaskControlsEnabled(false);
    writeLog(QStringLiteral("[前端] 后端进程已退出。\n"));
}

void MainWindow::handleBackendError(const QString& message) {
    statusLabel_->setText(QStringLiteral("后端错误"));
    writeLog(QStringLiteral("[进程错误] %1\n").arg(message));
    if (!backend_->isRunning()) {
        startButton_->setEnabled(true);
        closeBackendButton_->setEnabled(false);
        setModeControlsEnabled(false);
        setTaskControlsEnabled(false);
    }
}

void MainWindow::setModeControlsEnabled(bool enabled) {
    manualModeButton_->setEnabled(enabled);
    randomTestButton_->setEnabled(enabled);
    randomCountSpin_->setEnabled(enabled);
}

void MainWindow::setTaskControlsEnabled(bool enabled) {
    addTaskButton_->setEnabled(enabled);
    idleSliceButton_->setEnabled(enabled);
    finishInputButton_->setEnabled(enabled);
    taskNameEdit_->setEnabled(enabled);
    durationSpin_->setEnabled(enabled);
    prioritySpin_->setEnabled(enabled);
}

void MainWindow::writeLog(const QString& text) {
    outputView_->moveCursor(QTextCursor::End);
    outputView_->insertPlainText(text);
    outputView_->moveCursor(QTextCursor::End);
}