#include "embeddingworker.h"
#include <QCoreApplication>
#include <QFileInfo>
#include <QDir>
#include <QProcessEnvironment>
#include <QDebug>
EmbeddingWorker::EmbeddingWorker(QObject *parent):QObject(parent){
 deadline.setSingleShot(true);
 connect(&deadline,&QTimer::timeout,this,[this](){fail("Neural helper timeout");});
 connect(&process,&QProcess::readyReadStandardOutput,this,&EmbeddingWorker::receive);
 connect(&process,&QProcess::readyReadStandardError,this,[this](){auto data=process.readAllStandardError();if(!data.isEmpty())qInfo().noquote()<<QString::fromUtf8(data).trimmed();});
 connect(&process,static_cast<void(QProcess::*)(int,QProcess::ExitStatus)>(&QProcess::finished),this,[this](int,QProcess::ExitStatus){if(running)fail("Neural helper exited");});
 connect(&process,static_cast<void(QProcess::*)(QProcess::ProcessError)>(&QProcess::error),this,[this](QProcess::ProcessError){if(running)fail("Neural helper process error");});
}
EmbeddingWorker::~EmbeddingWorker(){stop();}
bool EmbeddingWorker::start(const QString &model,const QString &tokenizer,const QString &revision,const QString &cachePath){
 if(running||process.state()!=QProcess::NotRunning||model.isEmpty()||tokenizer.isEmpty()||revision.isEmpty()||cachePath.isEmpty())return false;
 const auto root=qgetenv("CURRENT_DEV_ROOT").isEmpty()?QString("/usr/share/harbour-current/lib"):QCoreApplication::applicationDirPath();
 const bool installed=qgetenv("CURRENT_DEV_ROOT").isEmpty();
 const auto helper=installed
     ? QCoreApplication::applicationFilePath()
     : QDir(root).filePath("current-neural-helper");
 if(!QFileInfo(helper).isExecutable())return false;
 auto env=QProcessEnvironment::systemEnvironment();
 env.insert("LD_LIBRARY_PATH",qgetenv("CURRENT_DEV_ROOT").isEmpty()?root:QDir(root).filePath("lib"));
 env.remove("LD_PRELOAD");
 process.setProcessEnvironment(env);
 running=true;ready=false;buffer.clear();
 process.readAllStandardOutput();process.readAllStandardError();
 deadline.start(30000);
 QStringList arguments{model,tokenizer,revision,cachePath};
 if(installed)arguments.prepend("--neural-worker");
 process.start(helper,arguments);
 return true;
}
bool EmbeddingWorker::request(const QString &id,const QString &headline){
 if(!running||!ready||id.isEmpty()||headline.isEmpty()||headline.toUtf8().size()>16384||queue.size()+(!active.isEmpty())>=32)return false;
 queue.enqueue(qMakePair(id,headline));pump();return true;
}
void EmbeddingWorker::pump(){
 if(!running||!ready||!active.isEmpty()||queue.isEmpty())return;
 auto job=queue.dequeue();active=job.first;
 auto line=job.second.toUtf8().toBase64()+"\n";
 deadline.start(15000);
 if(process.write(line)!=line.size())fail("Neural helper write failed");
}
void EmbeddingWorker::receive(){
 buffer+=process.readAllStandardOutput();
 if(!running){buffer.clear();return;}
 if(buffer.size()>8192){fail("Neural helper output exceeded limit");return;}
 int end;
 while(running&&(end=buffer.indexOf('\n'))>=0){
  auto line=buffer.left(end);buffer.remove(0,end+1);
  if(!ready){
   if(line!="READY 1"){fail("Neural helper initialization failed");return;}
   deadline.stop();ready=true;emit initialized(true,QString());pump();continue;
  }
  if(active.isEmpty()){fail("Unexpected neural helper response");return;}
  QByteArray bytes;QString error;
  if(line=="ERR")error="Inference failed";
  else if(line.startsWith("OK ")){
   auto encoded=line.mid(3);bytes=QByteArray::fromBase64(encoded);
   if(bytes.size()!=1536||bytes.toBase64()!=encoded){fail("Invalid neural helper vector");return;}
  }else{fail("Invalid neural helper protocol");return;}
  deadline.stop();auto id=active;active.clear();emit completed(id,bytes,error);pump();
 }
}
void EmbeddingWorker::fail(const QString &reason){
 if(!running)return;
 running=false;ready=false;deadline.stop();buffer.clear();
 auto id=active;active.clear();auto pending=queue;queue.clear();
 if(process.state()!=QProcess::NotRunning)process.kill();
 emit initialized(false,reason);
 if(!id.isEmpty())emit completed(id,QByteArray(),reason);
 while(!pending.isEmpty())emit completed(pending.dequeue().first,QByteArray(),reason);
}
bool EmbeddingWorker::stop(){
 running=false;ready=false;deadline.stop();active.clear();queue.clear();buffer.clear();
 if(process.state()!=QProcess::NotRunning){process.closeWriteChannel();if(!process.waitForFinished(200)){process.kill();process.waitForFinished(1000);}}
 return process.state()==QProcess::NotRunning;
}
