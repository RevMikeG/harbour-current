#include "e5encoder.h"
#include "embeddingcache.h"
#include <QCoreApplication>
#include <QByteArray>
#include <QDataStream>
#include <QIODevice>
#include <QElapsedTimer>
#include <iostream>
#include <memory>
#ifdef CURRENT_NEURAL_LIBRARY
extern "C" Q_DECL_EXPORT int current_neural_main(int argc,char **argv){
#else
int main(int argc,char **argv){
#endif
 QCoreApplication app(argc,argv);
 if(argc!=5)return 2;
 try{
  auto args=app.arguments();
  auto identity=EmbeddingCache::identity(args[1],args[2],args[3]);
  if(identity.isEmpty()){std::cerr<<"Current helper: invalid model files"<<std::endl;return 1;}
  EmbeddingCache cache(args[4]);
  std::unique_ptr<E5Encoder> encoder;std::string error;
  std::cout<<"READY 1"<<std::endl;
  std::string line;
  while(std::getline(std::cin,line)){
   if(line.size()>21848){std::cout<<"ERR"<<std::endl;continue;}
   QByteArray encoded=QByteArray::fromStdString(line),raw=QByteArray::fromBase64(encoded);
   if(raw.isEmpty()||raw.size()>16384||raw.toBase64()!=encoded){std::cout<<"ERR"<<std::endl;continue;}
   auto headline=QString::fromUtf8(raw.constData(),raw.size());
   QElapsedTimer timer;timer.start();
   auto v=cache.get(identity,headline);bool hit=!v.empty();
   if(!hit){
    if(!encoder){
     QElapsedTimer load;load.start();
     encoder.reset(new E5Encoder);
     if(!encoder->load(args[1].toUtf8().toStdString(),args[2].toUtf8().toStdString(),error)){std::cerr<<"Current helper: model load failed"<<std::endl;return 1;}
     std::cerr<<"Current: semantic model loaded ms "<<load.elapsed()<<std::endl;
    }
    v=encoder->encode(raw.toStdString(),error);if(v.size()==384)cache.put(identity,headline,v);
   }
   std::cerr<<"Current: semantic "<<(hit?"cache hit":"inference")<<" ok "<<(v.size()==384?"true":"false")<<" ms "<<timer.elapsed()<<std::endl;
   if(v.size()!=384){std::cout<<"ERR"<<std::endl;continue;}
   QByteArray bytes;QDataStream stream(&bytes,QIODevice::WriteOnly);stream.setByteOrder(QDataStream::LittleEndian);stream.setFloatingPointPrecision(QDataStream::SinglePrecision);
   for(float x:v)stream<<x;
   std::cout<<"OK "<<bytes.toBase64().constData()<<std::endl;
  }
  return 0;
 }catch(const std::exception &){std::cerr<<"Current helper: initialization or inference exception"<<std::endl;return 1;}
}
