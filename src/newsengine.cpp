#include "newsengine.h"
#include <QSqlQuery>
#include <QStandardPaths>
#include <QDir>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QXmlStreamReader>
#include <QDateTime>
#include <QRegularExpression>
#include <QSet>
#include <QTimer>
#include <algorithm>
static QSet<QString> words(const QString &s) {
 QSet<QString> out;
 const QSet<QString> stop={"this","that","with","from","have","will","your","about","their","after","there","which","what","when","more","news","says","were","been","they","into","over","than"};
 for(const auto &w:s.toLower().split(QRegularExpression("[^\\p{L}\\p{N}]+"),QString::SkipEmptyParts))
   if(w.size()>3&&!stop.contains(w)) out.insert(w);
 return out;
}
NewsEngine::NewsEngine(QObject *p):QObject(p) {
 auto path=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
 QDir().mkpath(path);
 db=QSqlDatabase::addDatabase("QSQLITE");
 db.setDatabaseName(path+"/news.sqlite");
 if(!db.open()){message="Database unavailable";return;}
 QSqlQuery q;
 q.exec("CREATE TABLE IF NOT EXISTS articles(url TEXT PRIMARY KEY,title TEXT,source TEXT,published INTEGER,saved INTEGER DEFAULT 0)");
 q.exec("CREATE TABLE IF NOT EXISTS interests(word TEXT PRIMARY KEY,weight REAL)");
}
QVariantList NewsEngine::articles() const {
 QVariantList result; QHash<QString,double> weights; QSqlQuery q("SELECT word,weight FROM interests");
 while(q.next()) weights.insert(q.value(0).toString(),q.value(1).toDouble());
 QSqlQuery a("SELECT url,title,source,published,saved FROM articles ORDER BY published DESC LIMIT 1500");
 while(a.next()){
  if(mode=="saved"&&!a.value(4).toBool())continue;
  if(mode=="local"&&a.value(2).toString()!="BBC Yorkshire")continue;
  double score=0;auto tokens=words(a.value(1).toString());
  for(const auto &w:tokens)score+=weights.value(w);
  score/=qMax(1,tokens.size());
  double age=qMax<qint64>(0,QDateTime::currentSecsSinceEpoch()-a.value(3).toLongLong())/3600.0;
  result.append(QVariantMap{{"url",a.value(0)},{"title",a.value(1)},{"source",a.value(2)},{"published",a.value(3)},{"saved",a.value(4)},{"score",score-age/24.0}});
 }
 if(mode=="personal")std::stable_sort(result.begin(),result.end(),[](const QVariant &a,const QVariant &b){return a.toMap().value("score").toDouble()>b.toMap().value("score").toDouble();});
 return result;
}
void NewsEngine::selectMode(const QString &m){mode=m;emit changed();}
void NewsEngine::feedback(const QString &url,int weight){
 if(weight!=1&&weight!=6&&weight!=-6)return;
 QSqlQuery q;q.prepare("SELECT title FROM articles WHERE url=?");q.addBindValue(url);if(!q.exec()||!q.next())return;
 auto tokens=words(q.value(0).toString());
 db.transaction();
 for(const auto &w:tokens){
 QSqlQuery i;i.prepare("INSERT OR IGNORE INTO interests(word,weight) VALUES(?,0)");i.addBindValue(w);i.exec();
 QSqlQuery u;u.prepare("UPDATE interests SET weight=max(-20,min(20,weight+?)) WHERE word=?");u.addBindValue(weight);u.addBindValue(w);u.exec();
 }
 db.commit();emit changed();
}
void NewsEngine::save(const QString &url){QSqlQuery q;q.prepare("UPDATE articles SET saved=1-saved WHERE url=?");q.addBindValue(url);q.exec();emit changed();}
void NewsEngine::resetLearning(){QSqlQuery q("DELETE FROM interests");emit changed();}
void NewsEngine::refresh(){
 if(busy()||!db.isOpen())return;
 const QList<QPair<QString,QString>> feeds={{"BBC News","https://feeds.bbci.co.uk/news/rss.xml"},{"BBC Technology","https://feeds.bbci.co.uk/news/technology/rss.xml"},{"BBC Yorkshire","https://feeds.bbci.co.uk/news/england/york_and_north_yorkshire/rss.xml"},{"The Guardian","https://www.theguardian.com/uk/rss"}};
 pending=feeds.size();message="Refreshing";emit changed();
 for(const auto &feed:feeds){
 QNetworkRequest request{QUrl(feed.second)};
 request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,QNetworkRequest::NoLessSafeRedirectPolicy);
 auto reply=network.get(request);
 QTimer::singleShot(30000,reply,[reply](){if(reply->isRunning())reply->abort();});
 connect(reply,&QNetworkReply::finished,this,[this,reply,feed](){
 if(reply->error()==QNetworkReply::NoError){
 QXmlStreamReader xml(reply->readAll());
 QString title,url,date;bool item=false;
 while(!xml.atEnd()){
 xml.readNext();
 if(xml.isStartElement()){
 auto n=xml.name();
 if(n=="item"||n=="entry"){item=true;title.clear();url.clear();date.clear();}
 else if(item&&n=="title")title=xml.readElementText(QXmlStreamReader::IncludeChildElements);
 else if(item&&n=="link"){auto href=xml.attributes().value("href");if(href.isEmpty())url=xml.readElementText();else if(xml.attributes().value("rel").isEmpty()||xml.attributes().value("rel")=="alternate")url=href.toString();}
 else if(item&&(n=="pubDate"||n=="published"||n=="updated"))date=xml.readElementText();
 }else if(xml.isEndElement()&&(xml.name()=="item"||xml.name()=="entry")){
 item=false;QUrl link(url.trimmed());
 if(!title.trimmed().isEmpty()&&link.isValid()&&!link.host().isEmpty()&&(link.scheme()=="https"||link.scheme()=="http")){
 auto time=QDateTime::fromString(date,Qt::RFC2822Date);if(!time.isValid())time=QDateTime::fromString(date,Qt::ISODate);
 QSqlQuery q;q.prepare("INSERT OR IGNORE INTO articles(url,title,source,published) VALUES(?,?,?,?)");q.addBindValue(link.toString());q.addBindValue(title.trimmed());q.addBindValue(feed.first);q.addBindValue(time.isValid()?time.toSecsSinceEpoch():QDateTime::currentSecsSinceEpoch());q.exec();
 }
 }
 }
 }else message="Some feeds could not be retrieved";
 reply->deleteLater();if(--pending==0){if(message=="Refreshing")message="Refresh complete";QSqlQuery q;q.prepare("DELETE FROM articles WHERE saved=0 AND published<?");q.addBindValue(QDateTime::currentSecsSinceEpoch()-14*86400);q.exec();}emit changed();
 });
 }
}
