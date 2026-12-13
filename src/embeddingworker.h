#pragma once
#include <QObject>
#include <QThread>
#include <QByteArray>
#include <QString>
#include <atomic>
#include <memory>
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
 QThread thread;
 QObject *context=nullptr;
 std::shared_ptr<std::atomic<bool>> cancelled;
 int queued=0;
 bool initializedOk=false;
};
