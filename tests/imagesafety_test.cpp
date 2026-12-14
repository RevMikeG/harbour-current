#include "../src/imagesafety.h"
#include <QTemporaryDir>
#include <QFile>
#include <cassert>
#include <iostream>
static void put(QDir dir,const QString &name,int size){
 QFile f(dir.filePath(name));assert(f.open(QIODevice::WriteOnly));assert(f.write(QByteArray(size,'x'))==size);
}
int main(){
 using namespace ImageSafety;
 assert(decode(QByteArray()).isNull());
 assert(decode(QByteArray("not an image")).isNull());
 assert(decode(QByteArray(2*1024*1024+1,'x')).isNull());
 QImage original(1200,600,QImage::Format_RGB32);original.fill(Qt::white);
 QByteArray encoded;QBuffer buffer(&encoded);assert(buffer.open(QIODevice::WriteOnly));assert(original.save(&buffer,"PNG"));
 const auto decoded=decode(encoded);assert(!decoded.isNull());assert(decoded.size()==QSize(960,480));
 QImage oversized(4097,1,QImage::Format_RGB32);oversized.fill(Qt::white);
 QByteArray bad;QBuffer b(&bad);assert(b.open(QIODevice::WriteOnly));assert(oversized.save(&b,"PNG"));assert(decode(bad).isNull());
 QTemporaryDir temporary;assert(temporary.isValid());QDir dir(temporary.path());
 put(dir,"a.jpg",10);put(dir,"b.jpg",10);put(dir,"c.jpg",10);put(dir,"other.txt",10);
 trim(dir,100,2);assert(dir.entryList(QStringList()<<"*.jpg",QDir::Files).size()==2);
 trim(dir,10,250);assert(dir.entryList(QStringList()<<"*.jpg",QDir::Files).size()==1);
 assert(dir.exists("other.txt"));trim(dir,0,0);assert(dir.entryList(QStringList()<<"*.jpg",QDir::Files).isEmpty());
 QUrl page("https://news.example.org/article");
 assert(publisherImage("<head><meta property='og:image' content='/photo.jpg'></head>",page)==QUrl("https://news.example.org/photo.jpg"));
 assert(publisherImage("<head><meta content='/photo.jpg?a=1&amp;b=2' property='og:image'></head>",page)==QUrl("https://news.example.org/photo.jpg?a=1&b=2"));
 assert(publisherImage("<head><meta property='og:image' content='http://news.example.org/photo.jpg'></head>",page).isEmpty());
 assert(publisherImage("<head><meta property='og:image' content='https://other.example.org/photo.jpg'></head>",page).isEmpty());
 assert(publisherImage("<head></head><meta property='og:image' content='/photo.jpg'>",page).isEmpty());
 std::cout<<"PASS: image decode, cache limits and publisher metadata fixtures\n";
}
