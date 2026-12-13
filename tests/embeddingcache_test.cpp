#include "../src/embeddingcache.h"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <cassert>
int main(int argc,char **argv){
 QCoreApplication app(argc,argv);
 QTemporaryDir dir;assert(dir.isValid());
 auto path=dir.path()+"/cache.sqlite";
 Semantic::Vector v(384,0);v[0]=1;
 {EmbeddingCache cache(path);assert(cache.ready());assert(cache.put("rev1","headline",v));assert(cache.get("rev1","headline").size()==384);assert(cache.get("rev2","headline").empty());assert(cache.get("rev1","changed headline").empty());assert(!cache.put("rev1","bad",Semantic::Vector(384,0)));}
 {EmbeddingCache cache(path);assert(cache.get("rev1","headline").size()==384);assert(cache.prune(0));assert(cache.get("rev1","headline").empty());}
}
