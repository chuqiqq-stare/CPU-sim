#pragma once

#include <QMainWindow>

class BackendAdapter;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QSpinBox;

// CPU 模拟器的主窗口：负责界面控件和用户操作，不直接管理子进程细节。
class MainWindow final : public QMainWindow {
	Q_OBJECT

public:
	explicit MainWindow(QWidget* parent = nullptr);
	~MainWindow() override;

private slots:
	void startBackend();
	void selectManualMode();
	void runRandomTest();
	void addTask();
	void sendIdleSlice();
	void finishTaskInput();
	void closeBackend();

	void appendBackendOutput(const QString& text);
	void appendBackendError(const QString& text);
	void handleBackendStarted();
	void handleBackendFinished(int exitCode);
	void handleBackendError(const QString& message);

private:
	void setModeControlsEnabled(bool enabled);
	void setTaskControlsEnabled(bool enabled);
	void writeLog(const QString& text);

	BackendAdapter* backend_ = nullptr;
	QLabel* statusLabel_ = nullptr;
	QLineEdit* taskNameEdit_ = nullptr;
	QSpinBox* durationSpin_ = nullptr;
	QSpinBox* prioritySpin_ = nullptr;
	QSpinBox* randomCountSpin_ = nullptr;
	QPushButton* startButton_ = nullptr;
	QPushButton* manualModeButton_ = nullptr;
	QPushButton* randomTestButton_ = nullptr;
	QPushButton* addTaskButton_ = nullptr;
	QPushButton* idleSliceButton_ = nullptr;
	QPushButton* finishInputButton_ = nullptr;
	QPushButton* closeBackendButton_ = nullptr;
	QPlainTextEdit* outputView_ = nullptr;
};
