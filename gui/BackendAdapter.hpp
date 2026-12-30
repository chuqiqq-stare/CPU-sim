#pragma once

#include <QObject>
#include <QProcess>
#include <QString>

class BackendAdapter final : public QObject {
	Q_OBJECT

public:
	explicit BackendAdapter(QObject* parent = nullptr);

	bool isRunning() const;
	void start(const QString& programPath);
	bool sendLine(const QString& line);
	void stop();

signals:
	void outputReceived(const QString& text);
	void started();
	void finished(int exitCode);
	void errorOccurred(const QString& message);

private:
	QProcess process_;
};
