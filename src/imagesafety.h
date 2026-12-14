#pragma once
#include <QImage>
#include <QImageReader>
#include <QBuffer>
#include <QDir>
#include <QRegularExpression>
#include <QUrl>
#include <QTextDocumentFragment>
#include "safenetwork.h"
namespace ImageSafety {
inline QImage decode(QByteArray data){
 if(data.isEmpty()||data.size()>2*1024*1024)return {};
 QBuffer buffer(&data);buffer.open(QIODevice::ReadOnly);
 QImageReader reader(&buffer);reader.setDecideFormatFromContent(true);
 const auto format=reader.format();const auto size=reader.size();
 if((format!="jpeg"&&format!="png")||size.width()<=0||size.height()<=0||size.width()>4096||size.height()>4096||qint64(size.width())*size.height()>8000000)return {};
 if(size.width()>960||size.height()>960)reader.setScaledSize(size.scaled(960,960,Qt::KeepAspectRatio));
 return reader.read();
}
inline void trim(QDir dir,qint64 maxBytes=32*1024*1024,int maxCount=250){
 qint64 bytes=0;int count=0;
 const auto files=dir.entryInfoList(QStringList()<<"*.jpg",QDir::Files|QDir::NoSymLinks,QDir::Time);
 for(const auto &f:files){
  if(count>=maxCount||f.size()>maxBytes-bytes){dir.remove(f.fileName());continue;}
  bytes+=f.size();++count;
 }
}
inline QUrl publisherImage(const QString &html,const QUrl &page){
 // Read only explicit Open Graph image metadata from the bounded HTML head.
 const auto head=html.left(256*1024).section(QRegularExpression("</head\\s*>",QRegularExpression::CaseInsensitiveOption),0,0);
 const QRegularExpression tags("<meta\\b[^>]*>",QRegularExpression::CaseInsensitiveOption);
 const QRegularExpression attrs("([\\w:-]+)\\s*=\\s*([\"'])(.*?)\\2",QRegularExpression::CaseInsensitiveOption);
 auto it=tags.globalMatch(head);
 while(it.hasNext()){
  QString property,content;auto fields=attrs.globalMatch(it.next().captured());
  while(fields.hasNext()){
   const auto field=fields.next();const auto name=field.captured(1).toLower();
   if(name=="property")property=field.captured(3).toLower();
   if(name=="content")content=field.captured(3);
  }
  if(property!="og:image"&&property!="og:image:secure_url")continue;
  if(content.isEmpty()||content.size()>4096)continue;
  // Decode the common entity without interpreting arbitrary HTML.
  content.replace("&amp;","&");
  const auto candidate=page.resolved(QUrl(content));
  if(SafeNetwork::httpsEndpoint(candidate)&&candidate.host().compare(page.host(),Qt::CaseInsensitive)==0)return candidate;
 }
 return {};
}
}
