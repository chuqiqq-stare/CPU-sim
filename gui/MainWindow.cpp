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
#include <QRegularExpressionValidator>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
	: QMainWindow(parent),
	  backend_(new BackendAdapter(this)),
	  statusLabel_(new QLabel(QStringLiteral("后端未启动"), this)),
	  taskNameEdit_(new QLineEdit(this)),
	  durationSpin_(new QSpinBox(this)),
	  prioritySpin_(new QSpinBox(this)),
	  randomCountSpin_(new QSpinBox(this)),
	  startButton_(new QPushButton(QStringLiteral("启动模拟器"), this)),
	  manualModeButton_(new QPushButton(QStringLiteral("指定任务模式 (t)"), this)),
	  randomTestButton_(new QPushButton(QStringLiteral("随机测试 (r)"), this)),
	  addButton_(new QPushButton(QStringLiteral("添加任务"), this)),
	  idleButton_(new QPushButton(QStringLiteral("空闲一个时间片"), this)),
	  finishButton_(new QPushButton(QStringLiteral("结束输入并调度"), this)),
	  closeBackendButton_(new QPushButton(QStringLiteral("关闭后端"), this)),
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

	auto* topRow = new QHBoxLayout;
	auto* heading = new QVBoxLayout;
	heading->addWidget(title);
	heading->addWidget(subtitle);
	topRow->addLayout(heading);
	topRow->addStretch();
	statusLabel_->setObjectName(QStringLiteral("statusBadge"));
	topRow->addWidget(statusLabel_, 0, Qt::AlignVCenter);
	page->addLayout(topRow);

	auto* backendCard = new QFrame(central);
	backendCard->setObjectName(QStringLiteral("card"));
	auto* backendLayout = new QHBoxLayout(backendCard);
	auto* backendDescription = new QLabel(
		QStringLiteral("后端进程\n启动独立的 cpu-sim.exe，并通过标准输入发送命令。"), backendCard);
	backendDescription->setObjectName(QStringLiteral("cardText"));
	backendLayout->addWidget(backendDescription);
	backendLayout->addStretch();
	backendLayout->addWidget(startButton_);
	backendLayout->addWidget(closeBackendButton_);
	page->addWidget(backendCard);

	auto* modeCard = new QFrame(central);
	modeCard->setObjectName(QStringLiteral("card"));
	auto* modeLayout = new QHBoxLayout(modeCard);
	auto* modeDescription = new QLabel(QStringLiteral("运行模式"), modeCard);
	modeDescription->setObjectName(QStringLiteral("sectionTitle"));
	modeLayout->addWidget(modeDescription);
	modeLayout->addWidget(manualModeButton_);
	modeLayout->addWidget(new QLabel(QStringLiteral("随机任务数"), modeCard));
	randomCountSpin_->setRange(1, 1000);
	randomCountSpin_->setValue(20);
	modeLayout->addWidget(randomCountSpin_);
	modeLayout->addWidget(randomTestButton_);
	modeLayout->addStretch();
	page->addWidget(modeCard);

	auto* taskCard = new QFrame(central);
	taskCard->setObjectName(QStringLiteral("card"));
	auto* taskLayout = new QVBoxLayout(taskCard);
	auto* taskHeading = new QLabel(QStringLiteral("任务输入"), taskCard);
	taskHeading->setObjectName(QStringLiteral("sectionTitle"));
	taskLayout->addWidget(taskHeading);

	auto* form = new QHBoxLayout;
	durationSpin_->setRange(1, 100);
	durationSpin_->setValue(7);
	prioritySpin_->setRange(-20, 19);
	prioritySpin_->setValue(0);
	taskNameEdit_->setPlaceholderText(QStringLiteral("任务名称（暂不支持空格）"));
	taskNameEdit_->setValidator(new QRegularExpressionValidator(
		QRegularExpression(QStringLiteral("[^\\s]+")), taskNameEdit_));

	auto* durationColumn = new QVBoxLayout;
	durationColumn->addWidget(new QLabel(QStringLiteral("长度（1–100）"), taskCard));
	durationColumn->addWidget(durationSpin_);
	auto* nameColumn = new QVBoxLayout;
	nameColumn->addWidget(new QLabel(QStringLiteral("任务名称"), taskCard));
	nameColumn->addWidget(taskNameEdit_);
	auto* priorityColumn = new QVBoxLayout;
	priorityColumn->addWidget(new QLabel(QStringLiteral("优先级（-20–19）"), taskCard));
	priorityColumn->addWidget(prioritySpin_);
	form->addLayout(durationColumn, 1);
	form->addLayout(nameColumn, 3);
	form->addLayout(priorityColumn, 1);
	taskLayout->addLayout(form);

	auto* actions = new QHBoxLayout;
	actions->addWidget(addButton_);
	actions->addWidget(idleButton_);
	actions->addWidget(finishButton_);
	actions->addStretch();
	taskLayout->addLayout(actions);
	page->addWidget(taskCard);

	auto* logHeading = new QLabel(QStringLiteral("后端输出"), central);
	logHeading->setObjectName(QStringLiteral("sectionTitle"));
	outputView_->setReadOnly(true);
	outputView_->setPlaceholderText(QStringLiteral("启动后端后，运行日志会显示在这里。"));
	outputView_->setObjectName(QStringLiteral("outputView"));
	page->addWidget(logHeading);
	page->addWidget(outputView_, 1);

	setCentralWidget(central);
	setStyleSheet(QStringLiteral(
		"QMainWindow, QWidget { background: #f3f6fb; color: #172033; }"
		"QLabel#pageTitle { font-size: 26px; font-weight: 700; color: #14213d; }"
		"QLabel#subtitle { color: #667085; font-size: 13px; }"
		"QLabel#sectionTitle { font-size: 16px; font-weight: 650; }"
		"QLabel#cardText { color: #475467; line-height: 1.4; }"
		"QLabel#statusBadge { background: #e7edf7; color: #344054; "
		"padding: 8px 14px; border-radius: 12px; font-weight: 600; }"
		"QFrame#card { background: white; border: 1px solid #e4e9f2; "
		"border-radius: 14px; }"
		"QLineEdit, QSpinBox, QPlainTextEdit { background: white; "
		"border: 1px solid #d0d5dd; border-radius: 8px; padding: 8px; }"
		"QPushButton { background: #315efb; color: white; border: 0; "
		"border-radius: 8px; padding: 10px 15px; font-weight: 600; }"
		"QPushButton:hover { background: #244de0; }"
		"QPushButton:disabled { background: #c8d0df; color: #667085; }"
		"QPlainTextEdit#outputView { font-family: Consolas, monospace; "
		"font-size: 12px; }"));

	setControlsEnabled(false);
	setModeSelectionEnabled(false);
	startButton_->setEnabled(true);

	connect(startButton_, &QPushButton::clicked, this, &MainWindow::startBackend);
	connect(manualModeButton_, &QPushButton::clicked, this, &MainWindow::enterManualMode);
	connect(randomTestButton_, &QPushButton::clicked, this, &MainWindow::runRandomTest);
	connect(addButton_, &QPushButton::clicked, this, &MainWindow::addTask);
	connect(idleButton_, &QPushButton::clicked, this, &MainWindow::sendIdleSlice);
	connect(finishButton_, &QPushButton::clicked, this, &MainWindow::finishTasks);
	connect(closeBackendButton_, &QPushButton::clicked, this, &MainWindow::closeBackend);
	connect(backend_, &BackendAdapter::outputReceived, this, &MainWindow::appendLog);
	connect(backend_, &BackendAdapter::started, this, [this] {
		statusLabel_->setText(QStringLiteral("后端运行中"));
		startButton_->setEnabled(false);
		setModeSelectionEnabled(true);
		appendLog(QStringLiteral("[前端] 后端已启动，请选择指定任务或随机测试模式。\n"));
	});
	connect(backend_, &BackendAdapter::finished, this, [this](int exitCode) {
		statusLabel_->setText(QStringLiteral("后端已退出（代码 %1）").arg(exitCode));
		setControlsEnabled(false);
		setModeSelectionEnabled(false);
		startButton_->setEnabled(true);
	});
	connect(backend_, &BackendAdapter::errorOccurred, this, [this](const QString& message) {
		statusLabel_->setText(QStringLiteral("后端错误"));
		appendLog(QStringLiteral("[错误] %1\n").arg(message));
	});
}

MainWindow::~MainWindow() {
	backend_->stop();
}

void MainWindow::startBackend() {
	const QString programPath = QCoreApplication::applicationDirPath()
		+ QStringLiteral("/cpu-sim.exe");
	appendLog(QStringLiteral("[前端] 启动后端：%1\n").arg(programPath));
	statusLabel_->setText(QStringLiteral("正在启动后端…"));
	backend_->start(programPath);
}

void MainWindow::enterManualMode() {
	if (!backend_->sendLine(QStringLiteral("t"))) {
		return;
	}
	setModeSelectionEnabled(false);
	setControlsEnabled(true);
	statusLabel_->setText(QStringLiteral("指定任务模式"));
	appendLog(QStringLiteral("[前端] 已发送 t，进入指定任务模式。\n"));
}

void MainWindow::runRandomTest() {
	if (!backend_->sendLine(QStringLiteral("r"))
		|| !backend_->sendLine(QString::number(randomCountSpin_->value()))) {
		return;
	}
	setModeSelectionEnabled(false);
	statusLabel_->setText(QStringLiteral("随机测试运行中"));
	appendLog(QStringLiteral("[前端] 已发送 r，随机任务数：%1。\n")
				  .arg(randomCountSpin_->value()));
}

void MainWindow::addTask() {
	const QString name = taskNameEdit_->text().trimmed();
	if (name.isEmpty() || name.contains(QRegularExpression(QStringLiteral("\\s")))) {
		appendLog(QStringLiteral("[提示] 任务名称不能为空或包含空白字符。\n"));
		return;
	}

	backend_->sendLine(QStringLiteral("1"));
	backend_->sendLine(QString::number(durationSpin_->value()));
	backend_->sendLine(name);
	backend_->sendLine(QString::number(prioritySpin_->value()));
	appendLog(QStringLiteral("[前端] 已提交任务：%1（长度 %2，优先级 %3）\n")
				  .arg(name)
				  .arg(durationSpin_->value())
				  .arg(prioritySpin_->value()));
	taskNameEdit_->clear();
}

void MainWindow::sendIdleSlice() {
	backend_->sendLine(QStringLiteral("2"));
	appendLog(QStringLiteral("[前端] 已发送空闲时间片命令。\n"));
}

void MainWindow::finishTasks() {
	backend_->sendLine(QStringLiteral("3"));
	appendLog(QStringLiteral("[前端] 已结束任务输入，等待后端调度完成。\n"));
	setControlsEnabled(false);
}

void MainWindow::closeBackend() {
	if (backend_->isRunning()) {
		backend_->sendLine(QStringLiteral("close"));
		statusLabel_->setText(QStringLiteral("正在关闭后端…"));
	}
}

void MainWindow::appendLog(const QString& text) {
	outputView_->moveCursor(QTextCursor::End);
	outputView_->insertPlainText(text);
	outputView_->moveCursor(QTextCursor::End);

	backendOutputBuffer_ += text;
	if (backendOutputBuffer_.contains(QStringLiteral("任务运行结束"))) {
		backendOutputBuffer_.clear();
		setControlsEnabled(false);
		if (backend_->isRunning()) {
			statusLabel_->setText(QStringLiteral("后端待命：请选择下一模式"));
			setModeSelectionEnabled(true);
		}
	}
}

void MainWindow::setControlsEnabled(bool enabled) {
	addButton_->setEnabled(enabled);
	idleButton_->setEnabled(enabled);
	finishButton_->setEnabled(enabled);
	closeBackendButton_->setEnabled(enabled);
	taskNameEdit_->setEnabled(enabled);
	durationSpin_->setEnabled(enabled);
	prioritySpin_->setEnabled(enabled);
}

void MainWindow::setModeSelectionEnabled(bool enabled) {
	manualModeButton_->setEnabled(enabled);
	randomCountSpin_->setEnabled(enabled);
	randomTestButton_->setEnabled(enabled);
	closeBackendButton_->setEnabled(enabled);
}

void MainWindow::closeEvent(QCloseEvent* event) {
	backend_->stop();
	event->accept();
}
