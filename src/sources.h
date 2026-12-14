#pragma once
#include <QString>
#include <QList>
struct NewsSource {
 QString name,url,region,language,country,category;
 bool optional;
 NewsSource(QString n,QString u,QString r,QString l,QString c=QString(),QString k="general",bool opt=false):name(n),url(u),region(r),language(l),country(c),category(k),optional(opt){}
};
inline QList<NewsSource> newsSources() {
 static const QList<NewsSource> catalog = {
 {"BBC News","https://feeds.bbci.co.uk/news/rss.xml","UK","en","GB","general"},
 {"BBC World","https://feeds.bbci.co.uk/news/world/rss.xml","World","en","GB","general"},
 {"BBC Technology","https://feeds.bbci.co.uk/news/technology/rss.xml","World","en","GB","technology"},
 {"BBC Science","https://feeds.bbci.co.uk/news/science_and_environment/rss.xml","World","en","GB","science"},
 {"BBC Business","https://feeds.bbci.co.uk/news/business/rss.xml","UK","en","GB","business"},
 {"BBC Yorkshire","https://feeds.bbci.co.uk/news/england/york_and_north_yorkshire/rss.xml","Yorkshire","en","GB","general"},
 {"The Guardian","https://www.theguardian.com/uk/rss","UK","en","GB","general"},
 {"Guardian World","https://www.theguardian.com/world/rss","World","en","GB","general"},
 {"The Register","https://www.theregister.com/headlines.atom","World","en","GB","technology"},
 {"Ars Technica","https://feeds.arstechnica.com/arstechnica/index","World","en","US","technology"},
 {"BBC Scotland","https://feeds.bbci.co.uk/news/scotland/rss.xml","Scotland","en","GB","general"},
 {"BBC Wales","https://feeds.bbci.co.uk/news/wales/rss.xml","Wales","en","GB","general"},
 {"BBC Northern Ireland","https://feeds.bbci.co.uk/news/northern_ireland/rss.xml","Northern Ireland","en","GB","general"},
 {"BBC Leeds","https://feeds.bbci.co.uk/news/england/leeds_and_west_yorkshire/rss.xml","Yorkshire","en","GB","general"},
 {"BBC Manchester","https://feeds.bbci.co.uk/news/england/manchester/rss.xml","North West","en","GB","general"},
 {"BBC London","https://feeds.bbci.co.uk/news/england/london/rss.xml","London","en","GB","general"},
 {"BBC Sport","https://feeds.bbci.co.uk/sport/rss.xml","World","en","GB","sport"},
 {"Guardian Environment","https://www.theguardian.com/environment/rss","World","en","GB","science"},
 {"Guardian Culture","https://www.theguardian.com/culture/rss","World","en","GB","culture"},
 {"Tagesschau","https://www.tagesschau.de/xml/rss2/","Germany","de","DE","general"},
 {"Deutsche Welle","https://rss.dw.com/rdf/rss-de-all","Germany","de","DE","general"},
 {"Heise","https://www.heise.de/rss/heise-atom.xml","Germany","de","DE","technology"}
 };
 return catalog;
}
