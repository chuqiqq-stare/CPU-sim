#include "BackendAdapter.hpp"
#include <QByteArray>
#include <QFileInfo>

// parent 由基类 QObject 接收；process_ 是成员对象，会按类定义自动构造。
BackendAdapter::BackendAdapter(QObject* parent)
	: QObject(parent) {
	// 分开保存 stdout 和 stderr，后面分别转成不同的 GUI 信号。
	process_.setProcessChannelMode(QProcess::SeparateChannels);

	// 后端进程启动成功后，通知界面更新状态。
	connect(&process_, &QProcess::started,
			this, &BackendAdapter::backendStarted);

	// stdout 有新字节时，读取当前缓冲区中的全部内容。
	connect(&process_, &QProcess::readyReadStandardOutput, this, [this] {
		const QByteArray bytes = process_.readAllStandardOutput();

		// 后端使用 UTF-8 输出；将本次收到的字节片段转成 QString。
		const QString text = QString::fromUtf8(bytes);

		// 转发给 GUI；片段可能不是完整的一行，界面可直接追加显示。
		emit standardOutputReceived(text);
	});

	// stderr 有新字节时也立即读取，避免错误输出堵在进程管道中。
	connect(&process_, &QProcess::readyReadStandardError, this, [this] {
		const QByteArray bytes = process_.readAllStandardError();

		// 按 UTF-8 解码错误输出，再通过独立信号交给界面展示。
		const QString text = QString::fromUtf8(bytes);
		emit standardErrorReceived(text);
	});

	// 进程正常结束或异常结束时都会触发；ExitStatus 这里不需要，界面先看退出码。
	connect(&process_, qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
			this, [this](int exitCode, QProcess::ExitStatus) {
				emit backendFinished(exitCode);
			});

	// 启动失败、进程崩溃等错误发生时，取 QProcess 提供的可读错误说明。
	connect(&process_, &QProcess::errorOccurred, this,
			[this](QProcess::ProcessError) {
				const QString message = process_.errorString();
				emit processErrorOccurred(message);
			});
}

// 适配器销毁时复用 stop()，确保它启动的后端进程不会成为孤儿进程。
BackendAdapter::~BackendAdapter() {
	stop();
}

bool BackendAdapter::isRunning()const{
	return process_.state() != QProcess::NotRunning;
}

void BackendAdapter::start(const QString& programPath){
    if(isRunning()){
        emit processErrorOccurred(QStringLiteral("后端已经在运行"));
        return;
    }

    process_.setProgram(programPath);//打开项目路径
    process_.setWorkingDirectory(QFileInfo(programPath).absolutePath());//检查是否是绝对路径
	process_.start();//运行项目
}

bool BackendAdapter::sendLine(const QString& line){
    if(process_.state()!=QProcess::Running){
        emit processErrorOccurred(QStringLiteral("后端未启动,无法发送命令"));
        return false;
    }

    if(line.contains('\n')||line.contains('\r')){
         emit processErrorOccurred(QStringLiteral("包含回车与换行,拒绝发送"));
         return false;
    }
    QByteArray byte=line.toUtf8();
    byte.append('\n');
    return process_.write(byte)==byte.size();
}

void BackendAdapter::stop(){
    if(process_.state()==QProcess::NotRunning){
        return;
    }

    process_.terminate();//请求退出，不保证后端马上退出
    if(!process_.waitForFinished(1000)){  //设置简短等待，避免无阻塞
        process_.kill();
        process_.waitForFinished(1200);
    }

}


