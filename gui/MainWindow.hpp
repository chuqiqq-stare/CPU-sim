#pragma once

#include <QMainWindow>
#include <QString>

class BackendAdapter;
class QCloseEvent;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QSpinBox;

class MainWindow final : public QMainWindow {
	Q_OBJECT

public:
	explicit MainWindow(QWidget* parent = nullptr);
	~MainWindow() override;

protected:
	void closeEvent(QCloseEvent* event) override;

private:
	void startBackend();
	void enterManualMode();
	void runRandomTest();
	void addTask();
	void sendIdleSlice();
	void finishTasks();
	void closeBackend();
	void appendLog(const QString& text);
	void setControlsEnabled(bool enabled);
	void setModeSelectionEnabled(bool enabled);

	BackendAdapter* backend_;
	QLabel* statusLabel_;
	QLineEdit* taskNameEdit_;
	QSpinBox* durationSpin_;
	QSpinBox* prioritySpin_;
	QSpinBox* randomCountSpin_;
	QPushButton* startButton_;
	QPushButton* manualModeButton_;
	QPushButton* randomTestButton_;
	QPushButton* addButton_;
	QPushButton* idleButton_;
	QPushButton* finishButton_;
	QPushButton* closeBackendButton_;
	QPlainTextEdit* outputView_;
	QString backendOutputBuffer_;
};
