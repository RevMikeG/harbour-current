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
 {"Ars Technica","https://feeds.arstechnica.com/arstechnica/index","World","en"}
 };
}
