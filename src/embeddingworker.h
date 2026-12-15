#pragma once
#include <QObject>
#include <QProcess>
#include <QTimer>
#include <QQueue>
#include <QPair>
#include <QByteArray>
#include <QString>
class EmbeddingWorker : public QObject {
 Q_OBJECT
public:
 explicit EmbeddingWorker(QObject *parent=nullptr);
 ~EmbeddingWorker();
 bool start(const QString &model,const QString &tokenizer,const QString &revision,const QString &cachePath);
 bool request(const QString &id,const QString &headline);
 void stop();
signals:
 void initialized(bool success,const QString &error);
 void completed(const QString &id,const QByteArray &embedding,const QString &error);
private:
 QProcess process;
 QTimer deadline;
 QQueue<QPair<QString,QString>> queue;
 QString active;
 QByteArray buffer;
 bool running=false,ready=false;
 void receive();
 void pump();
 void fail(const QString &reason);
};
