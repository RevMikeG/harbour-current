#include "newsengine.h"
#include "imagesafety.h"
#include <QSettings>
#include <QStandardPaths>
#include <QDir>
#include <QFileInfo>
#include <QCryptographicHash>
#include <QHostAddress>
#include <QSqlQuery>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#include <QImageReader>
#include <QImage>
#include <QBuffer>
#include <QSaveFile>

static QString cacheDirectory(){
 const auto path=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)+"/images";
 QDir().mkpath(path);
 return path;
}
bool NewsEngine::imagesEnabled() const {return QSettings().value("reader/images",false).toBool();}
void NewsEngine::setImagesEnabled(bool enabled){
 QSettings().setValue("reader/images",enabled);
 imageAttempted.clear();
 if(!enabled){const auto replies=imageNetwork.findChildren<QNetworkReply*>();for(auto reply:replies)if(reply->isRunning())reply->abort();}
 emit imagePreferenceChanged();
}
QString NewsEngine::imagePath(const QString &article) const {
 QSqlQuery q;q.prepare("SELECT image FROM article_images WHERE url=?");q.addBindValue(article);
 if(!q.exec()||!q.next())return {};
 const auto key=QCryptographicHash::hash(q.value(0).toString().toUtf8(),QCryptographicHash::Sha256).toHex();
 return cacheDirectory()+"/"+QString::fromLatin1(key)+".jpg";
}
QUrl NewsEngine::cachedImage(const QString &article) const {
 const auto path=imagePath(article);
 return !path.isEmpty()&&QFileInfo(path).isFile()?QUrl::fromLocalFile(path):QUrl();
}
void NewsEngine::requestImage(const QString &article){
 if(!imagesEnabled()||imagePending.size()>=3||imagePending.contains(article)||imageAttempted.contains(article))return;
 const auto path=imagePath(article);
 if(path.isEmpty()||QFileInfo(path).isFile())return;
 QSqlQuery q;q.prepare("SELECT image FROM article_images WHERE url=?");q.addBindValue(article);
 if(!q.exec()||!q.next())return;
 const QUrl target(q.value(0).toString());
 QHostAddress literal;
 if(!target.isValid()||target.scheme()!="https"||!target.userInfo().isEmpty()||(target.port()!=-1&&target.port()!=443)||!target.host().contains('.')||literal.setAddress(target.host())||target.host().endsWith(".local",Qt::CaseInsensitive))return;
 imagePending.insert(article);imageAttempted.insert(article);
 QNetworkRequest req(target);
 req.setAttribute(QNetworkRequest::CookieLoadControlAttribute,QNetworkRequest::Manual);
 req.setAttribute(QNetworkRequest::CookieSaveControlAttribute,QNetworkRequest::Manual);
 req.setRawHeader("Accept","image/jpeg,image/png");
 auto reply=imageNetwork.get(req);
 QTimer::singleShot(12000,reply,[reply](){if(reply->isRunning())reply->abort();});
 connect(reply,&QNetworkReply::downloadProgress,reply,[reply](qint64 n,qint64 total){if(n>2*1024*1024||total>2*1024*1024)reply->abort();});
 connect(reply,&QNetworkReply::finished,this,[this,reply,article,path](){
  bool ok=false;
  if(imagesEnabled()&&reply->error()==QNetworkReply::NoError&&reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt()==200){
   const auto image=ImageSafety::decode(reply->readAll());
   if(!image.isNull()){
    QSaveFile file(path);
    if(file.open(QIODevice::WriteOnly)&&image.save(&file,"JPEG",82))ok=file.commit();
   }
  }
  reply->deleteLater();imagePending.remove(article);
  if(ok){trimImages();emit imageAvailable(article);}
  emit imageRequestFinished();
 });
}
void NewsEngine::trimImages(){
 ImageSafety::trim(QDir(cacheDirectory()));
}

void NewsEngine::clearImageCache(){
 // Disable downloads before aborting; otherwise visible delegates immediately refill the cache.
 setImagesEnabled(false);
 QDir dir(cacheDirectory());
 for(const auto &file:dir.entryList(QStringList()<<"*.jpg",QDir::Files))dir.remove(file);
 emit imagePreferenceChanged();
}
