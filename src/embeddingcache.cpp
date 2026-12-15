#include "embeddingcache.h"
#include <QSqlQuery>
#include <QVariant>
#include <QUuid>
#include <QCryptographicHash>
#include <QDataStream>
#include <QDateTime>
#include <QByteArray>
#include <QIODevice>
#include <QFile>
#include <QFileInfo>
#include <QStringList>
QString EmbeddingCache::identity(const QString &model,const QString &tokenizer,const QString &revision){
 if(revision.isEmpty())return {};
 QCryptographicHash combined(QCryptographicHash::Sha256);
 combined.addData("current-e5-query-xlm-r-512-mean-l2-v1\n");
 combined.addData(revision.toUtf8());combined.addData("\n");
 for(const auto &path:QStringList{model,tokenizer}){
  QFile file(path);if(!file.open(QIODevice::ReadOnly))return {};
  QCryptographicHash hash(QCryptographicHash::Sha256);
  if(!hash.addData(&file))return {};
  combined.addData(hash.result());
 }
 return QString::fromLatin1(combined.result().toHex());
}
static QString key(const QString &headline){
 return QString::fromLatin1(QCryptographicHash::hash(headline.toUtf8(),QCryptographicHash::Sha256).toHex());
}
EmbeddingCache::EmbeddingCache(const QString &path):connection(QUuid::createUuid().toString()){
 db=QSqlDatabase::addDatabase("QSQLITE",connection);
 db.setDatabaseName(path);
 if(!db.open())return;
 QSqlQuery q(db);
 if(!q.exec("CREATE TABLE IF NOT EXISTS embeddings(revision TEXT NOT NULL,hash TEXT NOT NULL,vector BLOB NOT NULL,touched INTEGER NOT NULL,PRIMARY KEY(revision,hash))")||!q.exec("CREATE INDEX IF NOT EXISTS embedding_touched ON embeddings(touched)")||!prune())db.close();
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
 auto discard=[&](){QSqlQuery del(db);del.prepare("DELETE FROM embeddings WHERE revision=? AND hash=?");del.addBindValue(revision);del.addBindValue(key(headline));del.exec();};
 if(data.size()!=384*4){discard();return {};}
 QDataStream stream(data);stream.setByteOrder(QDataStream::LittleEndian);stream.setFloatingPointPrecision(QDataStream::SinglePrecision);
 Semantic::Vector v(384);
 for(float &x:v)stream>>x;
 if(stream.status()!=QDataStream::Ok||!Semantic::normalize(v)){discard();return {};}
 q.prepare("UPDATE embeddings SET touched=? WHERE revision=? AND hash=?");
 q.addBindValue(QDateTime::currentMSecsSinceEpoch());q.addBindValue(revision);q.addBindValue(key(headline));q.exec();
 return v;
}
bool EmbeddingCache::put(const QString &revision,const QString &headline,const Semantic::Vector &vector){
 if(!ready()||revision.isEmpty()||headline.isEmpty()||vector.size()!=384)return false;
 auto v=vector;if(!Semantic::normalize(v))return false;
 QByteArray data;QDataStream stream(&data,QIODevice::WriteOnly);stream.setByteOrder(QDataStream::LittleEndian);stream.setFloatingPointPrecision(QDataStream::SinglePrecision);
 for(float x:v)stream<<x;
 if(!db.transaction())return false;
 QSqlQuery q(db);q.prepare("INSERT OR REPLACE INTO embeddings(revision,hash,vector,touched) VALUES(?,?,?,?)");
 q.addBindValue(revision);q.addBindValue(key(headline));q.addBindValue(data);q.addBindValue(QDateTime::currentMSecsSinceEpoch());
 if(!q.exec()||!prune()||!db.commit()){db.rollback();return false;}return true;
}
bool EmbeddingCache::prune(int limit){
 if(!ready()||limit<0||limit>5000)return false;
 QSqlQuery q(db);q.prepare("DELETE FROM embeddings WHERE rowid IN (SELECT rowid FROM embeddings ORDER BY touched DESC,rowid DESC LIMIT -1 OFFSET ?)");
 q.addBindValue(limit);return q.exec();
}

bool EmbeddingCache::clear(){if(!ready())return false;QSqlQuery q(db);return q.exec("DELETE FROM embeddings");}
int EmbeddingCache::count() const {if(!ready())return -1;QSqlQuery q(db);return q.exec("SELECT COUNT(*) FROM embeddings")&&q.next()?q.value(0).toInt():-1;}
