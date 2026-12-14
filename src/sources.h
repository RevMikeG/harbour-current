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
 {"Heise","https://www.heise.de/rss/heise-atom.xml","Germany","de","DE","technology"},
 // European expansion: optional, independent of primary edition language.
 {"Le Monde","https://www.lemonde.fr/rss/une.xml","France","fr","FR","general",true},
 {"France 24","https://www.france24.com/fr/rss","France","fr","FR","general",true},
 {"RFI","https://www.rfi.fr/fr/rss","France","fr","FR","general",true},
 {"France 24 English","https://www.france24.com/en/rss","France","en","FR","general",true},
 {"Der Spiegel","https://www.spiegel.de/schlagzeilen/index.rss","Germany","de","DE","general",true},
 {"Die Zeit","https://newsfeed.zeit.de/index","Germany","de","DE","general",true},
 {"El País Internacional","https://feeds.elpais.com/mrss-s/pages/ep/site/elpais.com/section/internacional/portada","Spain","es","ES","general",true},
 {"El Mundo","https://e00-elmundo.uecdn.es/elmundo/rss/portada.xml","Spain","es","ES","general",true},
 {"ANSA","https://www.ansa.it/sito/notizie/topnews/topnews_rss.xml","Italy","it","IT","general",true},
 {"Internazionale","https://www.internazionale.it/sitemaps/rss.xml","Italy","it","IT","general",true},
 {"RAI News","https://www.rainews.it/rss/tutti","Italy","it","IT","general",true},
 {"NOS","https://feeds.nos.nl/nosnieuwsalgemeen","Netherlands","nl","NL","general",true},
 {"NU.nl","https://www.nu.nl/rss/Algemeen","Netherlands","nl","NL","general",true},
 {"TVN24","https://tvn24.pl/najnowsze.xml","Poland","pl","PL","general",true},
 {"Gazeta.pl","https://wiadomosci.gazeta.pl/pub/rss/wiadomosci.xml","Poland","pl","PL","general",true},
 {"ERT News","https://www.ertnews.gr/feed/","Greece","el","GR","general",true},
 {"in.gr","https://www.in.gr/feed/","Greece","el","GR","general",true},
 {"SVT Nyheter","https://www.svt.se/nyheter/rss.xml","Sweden","sv","SE","general",true},
 {"8 Sidor","https://8sidor.se/feed/","Sweden","sv","SE","general",true},
 {"RÚV English","https://www.ruv.is/rss/english","Iceland","en","IS","general",true},
 {"HotNews","https://hotnews.ro/feed/","Romania","ro","RO","general",true},
 {"Jutarnji list","https://www.jutarnji.hr/feed","Croatia","hr","HR","general",true},
 {"Politico Europe","https://www.politico.eu/feed/","Belgium","en","BE","general",true},
 {"Le Monde English International","https://www.lemonde.fr/en/international/rss_full.xml","France","en","FR","general",true},
 // Additional European sources; all explicitly opt-in.
 {"The Journal","https://www.thejournal.ie/feed/","Ireland","en","IE","general",true},
 {"BreakingNews.ie","https://feeds.breakingnews.ie/bntopstories","Ireland","en","IE","general",true},
 {"RTP Notícias","https://www.rtp.pt/noticias/rss","Portugal","pt","PT","general",true},
 {"NRK","https://www.nrk.no/nyheter/siste.rss","Norway","no","NO","general",true},
 {"DR Nyheder","https://www.dr.dk/nyheder/service/feeds/allenyheder","Denmark","da","DK","general",true},
 {"Yle News","https://yle.fi/rss/news","Finland","en","FI","general",true},
 {"ERR News","https://news.err.ee/rss","Estonia","en","EE","general",true},
 {"LSM English","https://eng.lsm.lv/rss/","Latvia","en","LV","general",true},
 {"Times of Malta","https://rss.timesofmalta.com/","Malta","en","MT","general",true},
 {"Cyprus Mail","https://cyprus-mail.com/feed","Cyprus","en","CY","general",true},
 {"Ukrainska Pravda","https://www.pravda.com.ua/rss/","Ukraine","uk","UA","general",true},
 {"UNIAN English","https://rss.unian.net/site/news_eng.rss","Ukraine","en","UA","general",true},
 {"Civil Georgia","https://civil.ge/feed","Georgia","en","GE","general",true},
 {"Meduza","https://meduza.io/rss/all","Russia","ru","RU","general",true},
 {"Moscow Times","https://www.themoscowtimes.com/rss/news","Russia","en","RU","general",true},
 {"Sky News","https://feeds.skynews.com/feeds/rss/home.xml","UK","en","GB","general",true},
 {"The Independent","https://www.independent.co.uk/rss","UK","en","GB","general",true},
 {"La Repubblica","https://www.repubblica.it/rss/homepage/rss2.0.xml","Italy","it","IT","general",true},
 {"Il Post","https://www.ilpost.it/feed/","Italy","it","IT","general",true},
 {"Franceinfo","https://www.francetvinfo.fr/titres.rss","France","fr","FR","general",true}
 };
 return catalog;
}
