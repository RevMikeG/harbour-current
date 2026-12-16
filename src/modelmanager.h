#pragma once
#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QCryptographicHash>
#include <QFile>
#include <QTimer>
#include <QTemporaryDir>
#include <QVector>
#include <memory>

// SPDX-License-Identifier: GPL-3.0-or-later
class ModelManager : public QObject {
 Q_OBJECT
 Q_PROPERTY(bool ready READ ready NOTIFY changed)
 Q_PROPERTY(bool busy READ busy NOTIFY changed)
 Q_PROPERTY(QString state READ state NOTIFY changed)
 Q_PROPERTY(double progress READ progress NOTIFY changed)
 Q_PROPERTY(bool hasFiles READ hasFiles NOTIFY changed)
public:
 explicit ModelManager(const QString &appData, QObject *parent=nullptr);
 ~ModelManager() override;
 bool ready() const { return m_state=="installed"; }
 bool busy() const { return m_state=="checking" || m_state=="downloading"; }
 QString state() const { return m_state; }
 double progress() const;
 bool hasFiles() const;
 Q_INVOKABLE void download();
 Q_INVOKABLE void cancel();
 Q_INVOKABLE void verify();
 // Only NewsEngine may remove files, after stopping its worker.
 void removeFiles();
signals:
 void changed();
 void modelReady();
private:
 struct Asset { QString path,name; QByteArray sha; qint64 bytes; };
 QVector<Asset> assets;
 QString root,m_state="missing",baseUrl;
 QNetworkAccessManager network;
 QNetworkReply *reply=nullptr;
 QTimer inactivity,absoluteLimit,verifyTimer;
 std::unique_ptr<QTemporaryDir> staging;
 QFile file;
 QCryptographicHash hash{QCryptographicHash::Sha256};
 int index=0,hops=0;
 qint64 doneBytes=0,received=0,total=0,redirectBytes=0;
 bool manifestOk=false;
 void setState(const QString &);
 void finishOperation(const QString &);
 void disposeReply(bool abort);
 void nextVerify();
 void verifyChunk();
 void nextDownload();
 void request(const QUrl &);
 bool drain();
 void replyFinished();
 void install();
 static bool allowed(const QUrl &);
};
