// SPDX-License-Identifier: GPL-3.0-or-later
#include "modelmanager.h"
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkRequest>
#include <QStorageInfo>
#include <QUrl>
#include <QStringList>
#include <QRegularExpression>

ModelManager::ModelManager(const QString &appData,QObject *parent):QObject(parent),root(appData){
 QFile manifest(":/current/e5-manifest.json");
 if(manifest.open(QIODevice::ReadOnly)){
  const auto doc=QJsonDocument::fromJson(manifest.readAll()).object();
  const auto repo=doc.value("repository").toString(),revision=doc.value("revision").toString();
  if(repo=="Xenova/multilingual-e5-small" && QRegularExpression("^[0-9a-f]{40}$").match(revision).hasMatch()){
   baseUrl="https://huggingface.co/"+repo+"/resolve/"+revision+"/";
   for(const auto &value:doc.value("files").toArray()){
    const auto a=value.toObject();
    Asset item{a.value("path").toString(),a.value("name").toString(),a.value("sha256").toString().toLatin1(),qint64(a.value("bytes").toDouble())};
    if(item.bytes<=0 || item.bytes>200000000 || !QRegularExpression("^[0-9a-f]{64}$").match(QString::fromLatin1(item.sha)).hasMatch())break;
    assets.append(item);total+=item.bytes;
   }
   manifestOk=assets.size()==2 && assets[0].name=="model.onnx" && assets[0].path=="onnx/model_quantized.onnx" && assets[1].name=="sentencepiece.bpe.model" && assets[1].path=="sentencepiece.bpe.model" && total==123377236;
  }
 }
 inactivity.setSingleShot(true);absoluteLimit.setSingleShot(true);verifyTimer.setSingleShot(true);
 connect(&inactivity,&QTimer::timeout,this,[this](){finishOperation("network-error");});
 connect(&absoluteLimit,&QTimer::timeout,this,[this](){finishOperation("network-error");});
 connect(&verifyTimer,&QTimer::timeout,this,&ModelManager::verifyChunk);
 QTimer::singleShot(0,this,[this](){if(!manifestOk)setState("manifest-error");else if(hasFiles())verify();});
}
ModelManager::~ModelManager(){disposeReply(true);file.close();}
void ModelManager::setState(const QString &s){m_state=s;emit changed();}
double ModelManager::progress() const{return total>0?qBound(0.0,double(doneBytes+received)/double(total),1.0):0.0;}
bool ModelManager::hasFiles() const{
 return QFileInfo::exists(root+"/models/model.onnx")||QFileInfo::exists(root+"/models/sentencepiece.bpe.model");
}
void ModelManager::disposeReply(bool abort){
 if(!reply)return;
 auto r=reply;reply=nullptr;disconnect(r,nullptr,this,nullptr);
 if(abort && r->isRunning())r->abort();
 r->deleteLater();
}
void ModelManager::finishOperation(const QString &state){
 inactivity.stop();absoluteLimit.stop();verifyTimer.stop();disposeReply(true);
 file.close();staging.reset();received=0;doneBytes=0;hash.reset();setState(state);
}
void ModelManager::verify(){
 if(busy()||ready())return;
 if(!manifestOk){setState("manifest-error");return;}
 if(!hasFiles()){setState("missing");return;}
 if(QFileInfo(root+"/models").isSymLink()){setState("integrity-error");return;}
 index=0;doneBytes=0;received=0;setState("checking");nextVerify();
}
void ModelManager::nextVerify(){
 if(index==assets.size()){received=0;setState("installed");emit modelReady();return;}
 const auto &a=assets[index];file.setFileName(root+"/models/"+a.name);
 const QFileInfo info(file.fileName());
 if(!info.isFile()||info.isSymLink()||info.size()!=a.bytes||!file.open(QIODevice::ReadOnly)){finishOperation("integrity-error");return;}
 hash.reset();received=0;verifyTimer.start(0);
}
void ModelManager::verifyChunk(){
 if(m_state!="checking")return;
 const auto &a=assets[index];const QByteArray bytes=file.read(256*1024);
 if(bytes.isEmpty()){
  if(file.error()!=QFile::NoError||received!=a.bytes||hash.result().toHex()!=a.sha){finishOperation("integrity-error");return;}
  file.close();doneBytes+=received;received=0;++index;nextVerify();return;
 }
 received+=bytes.size();if(received>a.bytes){finishOperation("integrity-error");return;}
 hash.addData(bytes);emit changed();verifyTimer.start(0);
}
bool ModelManager::allowed(const QUrl &u){
 const QString h=u.host().toLower();
 return u.isValid()&&u.scheme()=="https"&&u.userInfo().isEmpty()&&!u.hasFragment()&&(u.port()==-1||u.port()==443)&&
  (h=="huggingface.co"||h.endsWith(".huggingface.co")||h=="hf.co"||h.endsWith(".hf.co"));
}
void ModelManager::download(){
 if(busy()||ready())return;
 if(!manifestOk){setState("manifest-error");return;}
 if(!QDir().mkpath(root)||QFileInfo(root+"/models").isSymLink()){setState("storage-error");return;}
 QStorageInfo storage(root);
 if(!storage.isValid()||!storage.isReady()||storage.bytesAvailable()<150000000){setState("space-error");return;}
 staging.reset(new QTemporaryDir(root+"/.model-download-XXXXXX"));
 if(!staging->isValid()){finishOperation("storage-error");return;}
 index=0;received=0;doneBytes=0;setState("downloading");nextDownload();
}
void ModelManager::nextDownload(){
 if(index==assets.size()){install();return;}
 const auto &a=assets[index];file.setFileName(QDir(staging->path()).filePath(a.name));
 if(!file.open(QIODevice::WriteOnly|QIODevice::Truncate)){finishOperation("storage-error");return;}
 hash.reset();received=0;hops=0;absoluteLimit.start(20*60*1000);request(QUrl(baseUrl+a.path));
}
void ModelManager::request(const QUrl &u){
 if(!allowed(u)){finishOperation("network-error");return;}
 QNetworkRequest req(u);req.setAttribute(QNetworkRequest::FollowRedirectsAttribute,false);
 req.setRawHeader("User-Agent","Current/0.2.0 (Sailfish OS)");req.setRawHeader("Accept-Encoding","identity");
 redirectBytes=0;reply=network.get(req);reply->setReadBufferSize(256*1024);
 auto r=reply;
 connect(r,&QIODevice::readyRead,this,[this,r](){if(reply==r)drain();});
 connect(r,&QNetworkReply::finished,this,[this,r](){if(reply==r)replyFinished();});
 inactivity.start(45000);
}
bool ModelManager::drain(){
 if(!reply)return false;
 const int status=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
 if(status==0)return true;
 while(reply&&reply->bytesAvailable()>0){
  const auto bytes=reply->read(256*1024);if(bytes.isEmpty())break;
  inactivity.start(45000);
  if(status!=200){redirectBytes+=bytes.size();if(redirectBytes>65536){finishOperation("network-error");return false;}continue;}
  if(received+bytes.size()>assets[index].bytes){finishOperation("integrity-error");return false;}
  if(file.write(bytes)!=bytes.size()){finishOperation("storage-error");return false;}
  hash.addData(bytes);received+=bytes.size();emit changed();
 }
 return reply!=nullptr;
}
void ModelManager::replyFinished(){
 if(!drain())return;
 const int status=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
 const auto err=reply->error();
 const QUrl redirect=reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();
 const QUrl target=reply->url().resolved(redirect);
 disposeReply(false);
 if(err!=QNetworkReply::NoError){finishOperation("network-error");return;}
 if(status>=300&&status<400){
  if(redirect.isEmpty()||++hops>8||received!=0){finishOperation("network-error");return;}
  request(target);return;
 }
 if(status!=200){finishOperation("network-error");return;}
 const auto &a=assets[index];
 if(received!=a.bytes||hash.result().toHex()!=a.sha){finishOperation("integrity-error");return;}
 if(!file.flush()){finishOperation("storage-error");return;}
 file.close();inactivity.stop();absoluteLimit.stop();doneBytes+=received;received=0;++index;nextDownload();
}
void ModelManager::install(){
 // Publish the verified pair together. Never replace a verified installation.
 QDir parent(root);const QString incoming=QFileInfo(staging->path()).fileName();
 const QString backup=incoming+".old";const QFileInfo existing(root+"/models");
 if(existing.isSymLink()||(existing.exists()&&!existing.isDir())){finishOperation("storage-error");return;}
 const bool had=existing.exists();
 if(had&&!parent.rename("models",backup)){finishOperation("storage-error");return;}
 if(!parent.rename(incoming,"models")){
  if(had) {
    parent.rename(backup,"models");
  }
  finishOperation("storage-error");
  return;
 }
 staging.reset();
 // Remove only the two recognised assets; leave any unrelated files untouched.
 if(had){for(const auto &a:assets)QFile::remove(parent.filePath(backup+"/"+a.name));parent.rmdir(backup);}
 setState("installed");emit modelReady();
}
void ModelManager::cancel(){if(busy())finishOperation("cancelled");}
void ModelManager::removeFiles(){
 if(busy())return;
 if(QFileInfo(root+"/models").isSymLink()){setState("storage-error");return;}
 bool ok=true;
 for(const auto &name:QStringList{"model.onnx","sentencepiece.bpe.model"}){
  const QString p=root+"/models/"+name;const QFileInfo info(p);
  if((info.exists()||info.isSymLink())&&!QFile::remove(p))ok=false;
 }
 received=0;doneBytes=0;setState(ok?"missing":"storage-error");
}
