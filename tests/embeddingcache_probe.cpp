#include "../src/embeddingcache.h"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QDir>
#include <QFile>
#include <QSqlQuery>
#include <QCryptographicHash>
#include <QVariant>
#include <iostream>
#include <limits>
#include <cstdlib>
static void check(bool ok,const char *name){if(!ok){std::cerr<<"FAIL: "<<name<<std::endl;std::exit(1);}std::cout<<"PASS: "<<name<<std::endl;}
static void write(const QString &path,const QByteArray &data){QFile f(path);check(f.open(QIODevice::WriteOnly)&&f.write(data)==data.size(),"fixture write");}
int main(int argc,char **argv){
 QCoreApplication app(argc,argv);QTemporaryDir dir;
 check(dir.isValid(),"temporary test directory");
 auto model=QDir(dir.path()).filePath("model"),token=QDir(dir.path()).filePath("token"),db=QDir(dir.path()).filePath("cache.sqlite");
 write(model,"model-a");write(token,"token-a");
 auto id=EmbeddingCache::identity(model,token,"revision");
 check(id.size()==64&&id==EmbeddingCache::identity(model,token,"revision"),"stable model identity");
 write(model,"model-b");auto id2=EmbeddingCache::identity(model,token,"revision");
 check(id!=id2,"changed model invalidates namespace");
 write(token,"token-b");check(id2!=EmbeddingCache::identity(model,token,"revision"),"changed tokenizer invalidates namespace");
 check(id2!=EmbeddingCache::identity(model,token,"other"),"revision changes identity");
 check(EmbeddingCache::identity(QDir(dir.path()).filePath("missing"),token,"revision").isEmpty(),"missing artifact rejected");
 Semantic::Vector v(384,0);v[0]=1;
 {
 EmbeddingCache cache(db);check(cache.ready(),"cache opened");check(cache.get(id,"headline").empty(),"initial miss");
 check(cache.put(id,"headline",v),"write vector");check(cache.get(id,"headline").size()==384,"cache hit");
 check(cache.get(id2,"headline").empty(),"namespace isolation");
 check(!cache.put(id,"invalid",Semantic::Vector(383,1)),"wrong dimension rejected");
 auto invalid=v;invalid[1]=std::numeric_limits<float>::quiet_NaN();check(!cache.put(id,"invalid",invalid),"nonfinite rejected");
 check(!cache.put(id,"invalid",Semantic::Vector(384,0)),"zero vector rejected");
 }
 {
 EmbeddingCache cache(db);check(cache.get(id,"headline").size()==384,"persists across reopen");
 const QString connection="corrupt-fixture";
 {
 auto conn=QSqlDatabase::addDatabase("QSQLITE",connection);conn.setDatabaseName(db);check(conn.open(),"corruption fixture opened");
 QSqlQuery q(conn);check(q.exec("UPDATE embeddings SET vector=X'00'"),"inject malformed vector");q.finish();conn.close();
 }
 QSqlDatabase::removeDatabase(connection);
 check(cache.get(id,"headline").empty()&&cache.count()==0,"corrupt row discarded");
 check(cache.put(id,"headline",v),"corrupt entry replaceable");
 for(int i=0;i<5001;++i)if(!cache.put(id,QString::number(i),v)){check(false,"bounded insertion");}
 check(cache.count()==5000,"5000 row cap");
 check(cache.get(id,"5000").size()==384,"newest retained");
 check(cache.get(id,"0").empty(),"oldest evicted");
 check(cache.clear()&&cache.count()==0,"clear cache");
 }
 std::cout<<"PASS: persistent embedding cache smoke test"<<std::endl;
}
