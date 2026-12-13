#pragma once
#include <QString>
#include <QList>
struct NewsSource { QString name,url,region,language; };
inline QList<NewsSource> newsSources() {
 return {
 {"BBC News","https://feeds.bbci.co.uk/news/rss.xml","UK","en"},
 {"BBC World","https://feeds.bbci.co.uk/news/world/rss.xml","World","en"},
 {"BBC Technology","https://feeds.bbci.co.uk/news/technology/rss.xml","World","en"},
 {"BBC Science","https://feeds.bbci.co.uk/news/science_and_environment/rss.xml","World","en"},
 {"BBC Business","https://feeds.bbci.co.uk/news/business/rss.xml","UK","en"},
 {"BBC Yorkshire","https://feeds.bbci.co.uk/news/england/york_and_north_yorkshire/rss.xml","Yorkshire","en"},
 {"The Guardian","https://www.theguardian.com/uk/rss","UK","en"},
 {"Guardian World","https://www.theguardian.com/world/rss","World","en"},
 {"The Register","https://www.theregister.com/headlines.atom","World","en"},
 {"Ars Technica","https://feeds.arstechnica.com/arstechnica/index","World","en"},
 {"BBC Scotland","https://feeds.bbci.co.uk/news/scotland/rss.xml","Scotland","en"},
 {"BBC Wales","https://feeds.bbci.co.uk/news/wales/rss.xml","Wales","en"},
 {"BBC Northern Ireland","https://feeds.bbci.co.uk/news/northern_ireland/rss.xml","Northern Ireland","en"},
 {"BBC Leeds","https://feeds.bbci.co.uk/news/england/leeds_and_west_yorkshire/rss.xml","Yorkshire","en"},
 {"BBC Manchester","https://feeds.bbci.co.uk/news/england/manchester/rss.xml","North West","en"},
 {"BBC London","https://feeds.bbci.co.uk/news/england/london/rss.xml","London","en"},
 {"BBC Sport","https://feeds.bbci.co.uk/sport/rss.xml","World","en"},
 {"Guardian Environment","https://www.theguardian.com/environment/rss","World","en"},
 {"Guardian Culture","https://www.theguardian.com/culture/rss","World","en"},
 {"Tagesschau","https://www.tagesschau.de/xml/rss2/","Germany","de"},
 {"Deutsche Welle","https://rss.dw.com/rdf/rss-de-all","Germany","de"},
 {"Heise","https://www.heise.de/rss/heise-atom.xml","Germany","de"}
 };
}
