#include "embeddingworker.h"
#include "embeddingcache.h"
#include "e5encoder.h"
#include <QTimer>
#include <QDataStream>
#include <QIODevice>
#include <exception>
#include <QDebug>
#include <QElapsedTimer>
namespace {
struct State {
 std::unique_ptr<E5Encoder> encoder;
 std::unique_ptr<EmbeddingCache> cache;
 QString revision;
};
class WorkerContext : public QObject {
public:
 State state;
};
}
EmbeddingWorker::EmbeddingWorker(QObject *parent):QObject(parent){}
EmbeddingWorker::~EmbeddingWorker(){stop();}
bool EmbeddingWorker::start(const QString &model,const QString &tokenizer,const QString &revision,const QString &cachePath){
 if(context||revision.isEmpty()||model.isEmpty()||tokenizer.isEmpty()||cachePath.isEmpty())return false;
 auto token=std::make_shared<std::atomic<bool>>(false);cancelled=token;
 auto ctx=new WorkerContext;context=ctx;ctx->moveToThread(&thread);
 connect(&thread,&QThread::finished,ctx,&QObject::deleteLater);
 thread.start();
 QTimer::singleShot(0,ctx,[this,ctx,token,model,tokenizer,revision,cachePath](){
  if(token->load())return;
  std::string error;
  ctx->state.revision=EmbeddingCache::identity(model,tokenizer,revision);
  if(!ctx->state.revision.isEmpty())ctx->state.cache.reset(new EmbeddingCache(cachePath));
  bool ok=false;
  try {ctx->state.encoder.reset(new E5Encoder);ok=ctx->state.encoder->load(model.toStdString(),tokenizer.toStdString(),error);}
  catch(const std::exception &e){error=e.what();}
  auto message=QString::fromStdString(error);
  QTimer::singleShot(0,this,[this,token,ok,message](){if(token->load())return;initializedOk=ok;emit initialized(ok,message);});
 });
 return true;
}
bool EmbeddingWorker::request(const QString &id,const QString &headline){
 if(!context||!initializedOk||queued>=32||id.isEmpty()||headline.isEmpty()||headline.toUtf8().size()>16384)return false;
 ++queued;auto ctx=static_cast<WorkerContext*>(context);auto token=cancelled;
 QTimer::singleShot(0,ctx,[this,ctx,token,id,headline](){
  if(token->load())return;
  QElapsedTimer elapsed;elapsed.start();
  auto &state=ctx->state;Semantic::Vector v;
  if(state.cache)v=state.cache->get(state.revision,headline);
  const bool hit=!v.empty();
  std::string error;
  if(v.empty()){
   v=state.encoder->encode(headline.toUtf8().toStdString(),error);
   if(!v.empty()&&!token->load()&&state.cache)state.cache->put(state.revision,headline,v);
  }
  qInfo()<<"Current: semantic"<<(hit?"cache hit":"inference")<<"ok"<<(!v.empty())<<"ms"<<elapsed.elapsed();
  QByteArray bytes;QDataStream stream(&bytes,QIODevice::WriteOnly);stream.setByteOrder(QDataStream::LittleEndian);stream.setFloatingPointPrecision(QDataStream::SinglePrecision);
  for(float x:v)stream<<x;
  auto message=QString::fromStdString(error);
  QTimer::singleShot(0,this,[this,token,id,bytes,message](){if(token->load())return;--queued;emit completed(id,bytes,message);});
 });
 return true;
}
void EmbeddingWorker::stop(){
 if(!context)return;
 cancelled->store(true);thread.quit();thread.wait();
 context=nullptr;queued=0;initializedOk=false;cancelled.reset();
}
