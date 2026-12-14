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
 using SafeNetwork::feedRedirect;
 const QSet<QUrl> seen{origin};
 assert(feedRedirect(origin,origin,QUrl("/new.xml"),0,seen)==QUrl("https://news.example.org/new.xml"));
 assert(feedRedirect(origin,origin,QUrl("/feed.xml#fragment"),0,seen).isEmpty());
 assert(feedRedirect(origin,origin,QUrl("http://news.example.org/new.xml"),0,seen).isEmpty());
 assert(feedRedirect(origin,origin,QUrl("https://other.example.org/new.xml"),0,seen).isEmpty());
 assert(feedRedirect(origin,origin,QUrl("https://user:pass@news.example.org/new.xml"),0,seen).isEmpty());
 assert(feedRedirect(origin,origin,QUrl("https://news.example.org:8443/new.xml"),0,seen).isEmpty());
 assert(feedRedirect(origin,origin,QUrl("/new.xml"),3,seen).isEmpty());
 const QUrl reg("https://www.theregister.com/headlines.atom");
 const QUrl api("https://api.theregister.com/headlines.atom");
 assert(feedRedirect(reg,reg,api,0,QSet<QUrl>{reg})==api);
 assert(feedRedirect(reg,api,QUrl("https://evil.example.org/rss"),1,QSet<QUrl>{reg,api}).isEmpty());
 assert(feedRedirect(reg,api,reg,1,QSet<QUrl>{reg,api}).isEmpty());
 std::cout<<"PASS: 21 redirect policy checks\n";
}
