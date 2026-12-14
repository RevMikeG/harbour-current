#include "../src/safenetwork.h"
#include <QUrl>
#include <cassert>
#include <iostream>
int main(){
 const QUrl origin("https://news.example.org/feed.xml");
 using SafeNetwork::redirect;
 assert(redirect(origin,QUrl("/new.xml"),0)==QUrl("https://news.example.org/new.xml"));
 assert(redirect(origin,QUrl("https://news.example.org/new.xml"),2)==QUrl("https://news.example.org/new.xml"));
 assert(redirect(origin,QUrl("http://news.example.org/new.xml"),0).isEmpty());
 assert(redirect(origin,QUrl("https://other.example.org/new.xml"),0).isEmpty());
 assert(redirect(origin,QUrl("//other.example.org/new.xml"),0).isEmpty());
 assert(redirect(origin,QUrl("https://user:pass@news.example.org/new.xml"),0).isEmpty());
 assert(redirect(origin,QUrl("https://news.example.org:8443/new.xml"),0).isEmpty());
 assert(redirect(origin,QUrl("file:///etc/passwd"),0).isEmpty());
 assert(redirect(origin,QUrl("/new.xml"),3).isEmpty());
 assert(redirect(origin,QUrl(),0).isEmpty());
 assert(redirect(QUrl("http://news.example.org/feed.xml"),QUrl("/new.xml"),0).isEmpty());
 std::cout<<"PASS: 11 redirect policy checks\n";
}
