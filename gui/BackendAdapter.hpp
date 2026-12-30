#pragma once

#include <QObject>
#include <QProcess>
#include <QString>

// 负责启动控制台后端，并在 GUI 与后端标准输入/输出之间传递数据。
class BackendAdapter final : public QObject {
	Q_OBJECT

public:
	explicit BackendAdapter(QObject* parent = nullptr);
	~BackendAdapter() override;

	// 异步启动后端程序；programPath 应是 cpu-sim.exe 的完整路径。
	void start(const QString& programPath);

	// 将一行文本写入后端 stdin；函数会负责在行尾添加换行符。
	// 返回 true 表示数据已交给 QProcess 排队发送，不代表后端已处理命令。
	bool sendLine(const QString& line);

	// 请求后端正常结束；如果后端不退出，再由实现决定是否强制结束。
	void stop();

	// 判断后端当前是否处于 Starting 或 Running 状态。
	bool isRunning() const;

signals:
	// 后端 stdout/stderr 到达时发送文本片段。每次信号不保证恰好是一整行。
	void standardOutputReceived(const QString& text);
	void standardErrorReceived(const QString& text);

	// 后端进程启动、退出或发生启动/读写错误时通知界面。
	void backendStarted();
	void backendFinished(int exitCode);
	void processErrorOccurred(const QString& message);

private:
	QProcess process_;
};
