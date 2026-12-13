#include "embeddingcache.h"
#include <QSqlQuery>
#include <QVariant>
#include <QUuid>
#include <QCryptographicHash>
#include <QDataStream>
#include <QDateTime>
#include <QByteArray>
#include <QIODevice>
static QString key(const QString &headline){
 return QString::fromLatin1(QCryptographicHash::hash(headline.toUtf8(),QCryptographicHash::Sha256).toHex());
}
EmbeddingCache::EmbeddingCache(const QString &path):connection(QUuid::createUuid().toString()){
 db=QSqlDatabase::addDatabase("QSQLITE",connection);
 db.setDatabaseName(path);
 if(!db.open())return;
 QSqlQuery q(db);
 if(!q.exec("CREATE TABLE IF NOT EXISTS embeddings(revision TEXT NOT NULL,hash TEXT NOT NULL,vector BLOB NOT NULL,touched INTEGER NOT NULL,PRIMARY KEY(revision,hash))"))db.close();
}
EmbeddingCache::~EmbeddingCache(){
 db.close();db=QSqlDatabase();QSqlDatabase::removeDatabase(connection);
}
bool EmbeddingCache::ready() const{return db.isOpen();}
Semantic::Vector EmbeddingCache::get(const QString &revision,const QString &headline){
 if(!ready()||revision.isEmpty())return {};
 QSqlQuery q(db);q.prepare("SELECT vector FROM embeddings WHERE revision=? AND hash=?");
 q.addBindValue(revision);q.addBindValue(key(headline));
 if(!q.exec()||!q.next())return {};
 QByteArray data=q.value(0).toByteArray();q.finish();
 if(data.size()!=384*4)return {};
 QDataStream stream(data);stream.setByteOrder(QDataStream::LittleEndian);stream.setFloatingPointPrecision(QDataStream::SinglePrecision);
 Semantic::Vector v(384);
 for(float &x:v)stream>>x;
 if(stream.status()!=QDataStream::Ok||!Semantic::normalize(v))return {};
 q.prepare("UPDATE embeddings SET touched=? WHERE revision=? AND hash=?");
 q.addBindValue(QDateTime::currentMSecsSinceEpoch());q.addBindValue(revision);q.addBindValue(key(headline));q.exec();
 return v;
}
bool EmbeddingCache::put(const QString &revision,const QString &headline,const Semantic::Vector &vector){
 if(!ready()||revision.isEmpty()||headline.isEmpty()||vector.size()!=384)return false;
 auto v=vector;if(!Semantic::normalize(v))return false;
 QByteArray data;QDataStream stream(&data,QIODevice::WriteOnly);stream.setByteOrder(QDataStream::LittleEndian);stream.setFloatingPointPrecision(QDataStream::SinglePrecision);
 for(float x:v)stream<<x;
 QSqlQuery q(db);q.prepare("INSERT OR REPLACE INTO embeddings(revision,hash,vector,touched) VALUES(?,?,?,?)");
 q.addBindValue(revision);q.addBindValue(key(headline));q.addBindValue(data);q.addBindValue(QDateTime::currentMSecsSinceEpoch());
 return q.exec()&&prune();
}
bool EmbeddingCache::prune(int limit){
 if(!ready()||limit<0)return false;
 QSqlQuery q(db);q.prepare("DELETE FROM embeddings WHERE rowid IN (SELECT rowid FROM embeddings ORDER BY touched DESC,rowid DESC LIMIT -1 OFFSET ?)");
 q.addBindValue(limit);return q.exec();
}
