#include "BackendAdapter.hpp"

#include <QByteArray>
#include <QFileInfo>

BackendAdapter::BackendAdapter(QObject* parent) : QObject(parent) {
	process_.setProcessChannelMode(QProcess::SeparateChannels);

	connect(&process_, &QProcess::started, this, &BackendAdapter::started);
	connect(&process_, &QProcess::readyReadStandardOutput, this, [this] {
		const QByteArray bytes = process_.readAllStandardOutput();
		emit outputReceived(QString::fromUtf8(bytes));
	});
	connect(&process_, &QProcess::readyReadStandardError, this, [this] {
		const QByteArray bytes = process_.readAllStandardError();
		emit outputReceived(QStringLiteral("[后端错误] ") + QString::fromUtf8(bytes));
	});
	connect(&process_, &QProcess::errorOccurred, this, [this](QProcess::ProcessError) {
		emit errorOccurred(process_.errorString());
	});
	connect(&process_, qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
			this, [this](int exitCode, QProcess::ExitStatus) {
				emit finished(exitCode);
			});
}

bool BackendAdapter::isRunning() const {
	return process_.state() != QProcess::NotRunning;
}

void BackendAdapter::start(const QString& programPath) {
	if (isRunning()) {
		emit errorOccurred(QStringLiteral("后端已经在运行。"));
		return;
	}

	process_.setProgram(programPath);
	process_.setWorkingDirectory(QFileInfo(programPath).absolutePath());
	process_.start();
}

bool BackendAdapter::sendLine(const QString& line) {
	if (process_.state() != QProcess::Running) {
		emit errorOccurred(QStringLiteral("后端尚未启动，无法发送命令。"));
		return false;
	}

	QByteArray bytes = line.toUtf8();
	bytes.append('\n');
	return process_.write(bytes) == bytes.size();
}

void BackendAdapter::stop() {
	if (process_.state() == QProcess::NotRunning) {
		return;
	}

	process_.terminate();
	if (!process_.waitForFinished(1200)) {
		process_.kill();
		process_.waitForFinished(1200);
	}
}
