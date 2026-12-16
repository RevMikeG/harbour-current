#include "newsengine.h"
#include "safenetwork.h"
#include "ranking.h"
#include "stories.h"
#include <QStringList>
#include <QVector>
#include "sources.h"
#include <QHash>
#include <QSettings>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QDir>
#include <QNetworkReply>
#include <QHostAddress>
#include <QNetworkRequest>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <QDateTime>
#include <QRegularExpression>
#include <QSet>
#include <QTimer>
#include <algorithm>
#include <QDataStream>
#include <QIODevice>
#include <QTextDocument>
#include <QTextDocumentFragment>
#include <QTextCodec>
#include <QElapsedTimer>
#include <QDebug>
#include <QGuiApplication>
#include <QFile>
// Render feed markup to inert plain text, never load embedded resources.
static QString feedText(QString html){
 html=html.left(256*1024);
 html.remove(QRegularExpression("<(script|style|iframe|object)\\b[^>]*>[\\s\\S]*?</\\1\\s*>",QRegularExpression::CaseInsensitiveOption));
 return QTextDocumentFragment::fromHtml(html).toPlainText().trimmed().left(64000);
}
#ifdef CURRENT_WITH_E5
static QSet<QString> storyNumbers(const QString &title){
 QSet<QString> numbers;
 auto matches=QRegularExpression("[0-9]+").globalMatch(title);
 while(matches.hasNext())numbers.insert(matches.next().captured());
 return numbers;
}
#endif
static QString publisherOf(const QString &source){
 if(source.startsWith("GDELT:"))return source.section(':',2);
 if(source.startsWith("BBC "))return "BBC";
 if(source.startsWith("Guardian ")||source=="The Guardian")return "Guardian";
 return source;
}
static QSet<QString> words(const QString &s) {
 QSet<QString> out;
 const QSet<QString> stop={"this","that","with","from","have","will","your","about","their","after","there","which","what","when","more","news","says","were","been","they","into","over","than"};
 for(const auto &w:s.toLower().split(QRegularExpression("[^\\p{L}\\p{N}]+"),QString::SkipEmptyParts))
   if(w.size()>3&&!stop.contains(w)) out.insert(w);
 return out;
}
NewsEngine::NewsEngine(QObject *p):QObject(p) {
 // Connect before exposing the engine to QML, so invalidation precedes bindings.
 connect(this,&NewsEngine::changed,this,[this](){articleCacheValid=false;},Qt::DirectConnection);
 auto path=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
 QDir().mkpath(path);
 db=QSqlDatabase::addDatabase("QSQLITE");
 db.setDatabaseName(path+"/news.sqlite");
 if(!db.open()){message=
//% "Database unavailable"
qtTrId("current-database-unavailable");return;}
 QSqlQuery q;
 q.exec("CREATE TABLE IF NOT EXISTS feed_health(name TEXT PRIMARY KEY,url TEXT,attempt INTEGER,success INTEGER,state TEXT,http INTEGER,reason TEXT,articles INTEGER)");
 q.exec("CREATE TABLE IF NOT EXISTS articles(url TEXT PRIMARY KEY,title TEXT,source TEXT,published INTEGER,saved INTEGER DEFAULT 0)");
 q.exec("CREATE TABLE IF NOT EXISTS publisher_text(url TEXT PRIMARY KEY,body TEXT NOT NULL)");
 q.exec("CREATE TABLE IF NOT EXISTS article_images(url TEXT PRIMARY KEY,image TEXT NOT NULL)");
 q.exec("CREATE TABLE IF NOT EXISTS article_content(url TEXT PRIMARY KEY,summary TEXT,body TEXT,author TEXT)");
 q.exec("CREATE TABLE IF NOT EXISTS interests(word TEXT PRIMARY KEY,weight REAL)");
 q.exec("CREATE TABLE IF NOT EXISTS interest_times(word TEXT PRIMARY KEY,updated INTEGER)");
 q.exec("CREATE TABLE IF NOT EXISTS opened(url TEXT PRIMARY KEY,opened INTEGER)");
 q.exec("CREATE TABLE IF NOT EXISTS semantic_events(url TEXT PRIMARY KEY,title TEXT NOT NULL,weight REAL NOT NULL,updated INTEGER NOT NULL)");
#ifdef CURRENT_WITH_E5
 startSemantic(path);
#endif
}

QList<NewsSource> NewsEngine::allSources() const {
 auto list=newsSources();
 for(const auto &entry:QSettings().value("customFeeds").toList()){
  const auto m=entry.toMap();
  list.append(NewsSource(m.value("name").toString(),m.value("url").toString(),m.value("region").toString(),m.value("language").toString(),m.value("country").toString(),m.value("category").toString(),true));
 }
 return list;
}
static bool customMetadata(const QString &country,const QString &category,const QString &language){
 const QStringList categories={"general","technology","sport","business","science","culture","politics","education","academia","church"};
 return QRegularExpression("^[A-Z]{2}$").match(country).hasMatch() && categories.contains(category) && QRegularExpression("^[a-z]{2,3}$").match(language).hasMatch();
}
static bool customEndpoint(const QUrl &url){
 if(!SafeNetwork::httpsEndpoint(url)||url.hasFragment()||!url.host().contains('.')||url.host().endsWith(".local",Qt::CaseInsensitive)||url.host().endsWith(".localhost",Qt::CaseInsensitive))return false;
 QHostAddress address;
 return !address.setAddress(url.host());
}
void NewsEngine::addCustomSource(const QString &raw,const QString &label,const QString &country,const QString &category,const QString &language){
 validateCustomSource(QString(),raw,label,country,category,language);
}
void NewsEngine::editCustomSource(const QString &oldName,const QString &raw,const QString &label,const QString &country,const QString &category,const QString &language){
 validateCustomSource(oldName,raw,label,country,category,language);
}
void NewsEngine::validateCustomSource(const QString &oldName,const QString &raw,const QString &label,const QString &country,const QString &category,const QString &language){
 if(busy()||customValidating)return;
 const QUrl url(raw.trimmed(),QUrl::StrictMode);
 auto entries=QSettings().value("customFeeds").toList();
 bool existing=false;for(const auto &entry:entries)if(entry.toMap().value("name").toString()==oldName)existing=true;
 if(!customEndpoint(url)||!customMetadata(country,category,language)||(oldName.isEmpty()?entries.size()>=200:!existing)||raw.size()>2048){
  customStatus=
//% "Invalid feed address or subscription details."
qtTrId("current-custom-invalid");emit customValidationChanged();return;
 }
 for(const auto &s:allSources())if(s.name!=oldName&&QUrl(s.url)==url){
  customStatus=
//% "A subscription with this name or address already exists, or the name is missing."
qtTrId("current-custom-duplicate");emit customValidationChanged();return;
 }
 customValidating=true;customStatus=
//% "Checking feed…"
qtTrId("current-custom-validating");emit customValidationChanged();
 validateCustomHop(oldName,url,url,label,country,category,language,0,QSet<QUrl>());
}
void NewsEngine::validateCustomHop(const QString &oldName,const QUrl &origin,const QUrl &url,const QString &label,const QString &country,const QString &category,const QString &language,int hops,QSet<QUrl> visited){
 visited.insert(url);
 QNetworkRequest req(url);
 req.setRawHeader("User-Agent","Current (Sailfish news reader)");
 req.setAttribute(QNetworkRequest::CookieLoadControlAttribute,QNetworkRequest::Manual);
 req.setAttribute(QNetworkRequest::CookieSaveControlAttribute,QNetworkRequest::Manual);
 auto reply=customNetwork.get(req);
 QTimer::singleShot(30000,reply,[reply](){if(reply->isRunning())reply->abort();});
 connect(reply,&QNetworkReply::downloadProgress,reply,[reply](qint64 n,qint64){if(n>4*1024*1024)reply->abort();});
 connect(reply,&QNetworkReply::finished,this,[this,reply,oldName,origin,url,label,country,category,language,hops,visited](){
  const int status=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
  if(reply->error()==QNetworkReply::NoError&&(status==301||status==302||status==303||status==307||status==308)){
   const auto next=SafeNetwork::feedRedirect(origin,url,reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl(),hops,visited);
   if(customEndpoint(next)){reply->deleteLater();validateCustomHop(oldName,origin,next,label,country,category,language,hops+1,visited);return;}
  }
  QString title;bool root=false,valid=false;int depth=0;
  if(reply->error()==QNetworkReply::NoError&&status>=200&&status<300){
   const auto data=reply->readAll();
   if(data.size()<=4*1024*1024){
    QXmlStreamReader xml(data);
    while(!xml.atEnd()){
     xml.readNext();
     if(xml.isStartElement()){
      ++depth;
      if(!root){root=true;valid=xml.name()=="rss"||xml.name()=="feed"||xml.name()=="RDF";if(!valid)break;}
      if(title.isEmpty()&&depth<=3&&xml.name()=="title"){title=xml.readElementText(QXmlStreamReader::IncludeChildElements);--depth;}
     }else if(xml.isEndElement())--depth;
     else if(xml.isDTD()){valid=false;break;}
    }
    valid=valid&&!xml.hasError();
   }
  }
  if(valid){
   const QString name=(label.trimmed().isEmpty()?feedText(title):label.simplified()).left(120);
   bool duplicate=name.isEmpty()||name.startsWith("GDELT:",Qt::CaseInsensitive);
   for(const auto &s:allSources())if(s.name!=oldName&&(s.name.compare(name,Qt::CaseInsensitive)==0||QUrl(s.url)==url))duplicate=true;
   if(duplicate)customStatus=
//% "A subscription with this name or address already exists, or the name is missing."
qtTrId("current-custom-duplicate");
   else{
    QSettings settings;auto entries=settings.value("customFeeds").toList();
    const QVariantMap record{{"name",name},{"url",url.toString()},{"region",country=="GB"?"UK":country=="DE"?"Germany":"World"},{"country",country},{"category",category},{"language",language}};
    bool ok=true;
    if(!oldName.isEmpty()&&name!=oldName){
     if(!db.transaction())ok=false;
     else{
      QSqlQuery q;q.prepare("UPDATE articles SET source=? WHERE source=?");q.addBindValue(name);q.addBindValue(oldName);
      if(!q.exec()||!db.commit()){db.rollback();ok=false;}
     }
    }
    if(ok){
     if(oldName.isEmpty())entries.append(record);
     else for(int i=0;i<entries.size();++i)if(entries.at(i).toMap().value("name").toString()==oldName){entries[i]=record;break;}
     settings.setValue("customFeeds",entries);
     auto enabled=settings.value("enabledOptionalSources").toStringList();
     if(oldName.isEmpty()||enabled.contains(oldName)){enabled.removeAll(oldName);if(!enabled.contains(name))enabled.append(name);}
     settings.setValue("enabledOptionalSources",enabled);
     if(!oldName.isEmpty()&&oldName!=name){
      auto followed=followedSources();if(followed.removeAll(oldName)>0){if(!followed.contains(name))followed.append(name);settings.setValue("following/sources",followed);}
     }
     customStatus=qtTrId(oldName.isEmpty()?"current-custom-added":"current-custom-updated");emit changed();
    }else customStatus=
//% "Invalid feed address or subscription details."
qtTrId("current-custom-invalid");
   }
  }else customStatus=
//% "Feed could not be validated (HTTP %1). Enter the direct HTTPS RSS or Atom address."
qtTrId("current-custom-failed").arg(status);
  reply->deleteLater();customValidating=false;emit customValidationChanged();
 });
}

QString NewsEngine::exportOpml() const {
 QString result;QXmlStreamWriter xml(&result);xml.setAutoFormatting(true);
 xml.writeStartDocument();xml.writeStartElement("opml");xml.writeAttribute("version","2.0");
 xml.writeStartElement("head");xml.writeTextElement("title","Current subscriptions");xml.writeEndElement();
 xml.writeStartElement("body");
 const auto disabled=QSettings().value("disabledSources").toStringList(),enabled=QSettings().value("enabledOptionalSources").toStringList();
 for(const auto &s:allSources()){
  if(s.optional?!enabled.contains(s.name):disabled.contains(s.name))continue;
  xml.writeEmptyElement("outline");xml.writeAttribute("type","rss");xml.writeAttribute("text",s.name);xml.writeAttribute("title",s.name);xml.writeAttribute("xmlUrl",s.url);
  xml.writeAttribute("currentCountry",s.country);xml.writeAttribute("currentCategory",s.category);xml.writeAttribute("currentLanguage",s.language);
 }
 xml.writeEndElement();xml.writeEndElement();xml.writeEndDocument();return result;
}
QVariantMap NewsEngine::previewOpml(const QString &input) const {
 QVariantList rows;int skipped=0;bool valid=false,root=false,body=false;int depth=0;
 if(input.size()>512*1024)return {{"valid",false},{"rows",rows},{"skipped",0}};
 QSet<QString> names,urls;QHash<QString,QString> knownUrls;
 for(const auto &s:allSources()){names.insert(s.name.toCaseFolded());knownUrls.insert(QUrl(s.url).toString(QUrl::FullyEncoded),s.name);}
 int available=qMax(0,200-QSettings().value("customFeeds").toList().size());
 QXmlStreamReader xml(input);
 while(!xml.atEnd()){
  xml.readNext();
  if(xml.isDTD()){valid=false;break;}
  if(xml.isStartElement()){
   ++depth;if(depth>32){valid=false;break;}
   if(!root){root=true;valid=xml.name()=="opml";if(!valid)break;}
   else if(depth==2&&xml.name()=="body")body=true;
   else if(body&&xml.name()=="outline"){
    const auto attrs=xml.attributes();const QString raw=attrs.value("xmlUrl").toString();
    if(raw.isEmpty())continue;
    if(rows.size()+skipped>=1000){valid=false;break;}
    const QUrl url(raw,QUrl::StrictMode);const QString key=url.toString(QUrl::FullyEncoded);
    if(raw.size()>2048||urls.contains(key)){++skipped;continue;}
    urls.insert(key);
    if(knownUrls.contains(key)){rows.append(QVariantMap{{"name",knownUrls.value(key)},{"existing",true}});continue;}
    if(!customEndpoint(url)||available<=0){++skipped;continue;}
    QString name=attrs.value("title").toString().simplified().left(120);
    if(name.isEmpty())name=attrs.value("text").toString().simplified().left(120);
    if(name.isEmpty())name=url.host();
    if(name.startsWith("GDELT:",Qt::CaseInsensitive)||names.contains(name.toCaseFolded())){++skipped;continue;}
    QString country=attrs.value("currentCountry").toString(),category=attrs.value("currentCategory").toString(),lang=attrs.value("currentLanguage").toString();
    if(!customMetadata(country,category,lang)){country="GB";category="general";lang="en";}
    names.insert(name.toCaseFolded());--available;
    rows.append(QVariantMap{{"name",name},{"url",url.toString()},{"country",country},{"category",category},{"language",lang},{"region",country=="GB"?"UK":country=="DE"?"Germany":"World"},{"existing",false}});
   }
  }else if(xml.isEndElement()){if(depth==2&&xml.name()=="body")body=false;--depth;}
 }
 valid=valid&&!xml.hasError()&&depth==0;
 if(!valid)rows.clear();
 return {{"valid",valid},{"rows",rows},{"skipped",skipped}};
}
int NewsEngine::importOpml(const QString &input){
 if(busy()||customValidating)return -1;
 const auto preview=previewOpml(input);if(!preview.value("valid").toBool())return -1;
 QSettings settings;auto entries=settings.value("customFeeds").toList();auto enabled=settings.value("enabledOptionalSources").toStringList();auto disabled=settings.value("disabledSources").toStringList();
 int count=0;
 for(const auto &entry:preview.value("rows").toList()){
  auto m=entry.toMap();
  if(m.take("existing").toBool()){
   continue;
  }else {entries.append(m);}
  ++count;
 }
 settings.setValue("customFeeds",entries);settings.setValue("enabledOptionalSources",enabled);settings.setValue("disabledSources",disabled);emit changed();return count;
}

void NewsEngine::removeCustomSource(const QString &name){
 if(busy()||customValidating)return;
 QSettings settings;auto entries=settings.value("customFeeds").toList();
 for(int i=0;i<entries.size();++i)if(entries.at(i).toMap().value("name").toString()==name){
  entries.removeAt(i);settings.setValue("customFeeds",entries);
  auto enabled=settings.value("enabledOptionalSources").toStringList();enabled.removeAll(name);settings.setValue("enabledOptionalSources",enabled);
  emit changed();return;
 }
}
void NewsEngine::updateCustomSource(const QString &name,const QString &country,const QString &category,const QString &language){
 if(busy()||customValidating||!customMetadata(country,category,language))return;
 QSettings settings;auto entries=settings.value("customFeeds").toList();
 for(int i=0;i<entries.size();++i){
  auto m=entries.at(i).toMap();if(m.value("name").toString()!=name)continue;
  m.insert("country",country);m.insert("category",category);m.insert("language",language);m.insert("region",country=="GB"?"UK":country=="DE"?"Germany":"World");
  entries[i]=m;settings.setValue("customFeeds",entries);emit changed();return;
 }
}

QString NewsEngine::region() const {return QSettings().value("edition/region",language()=="de"?"Germany":"UK").toString();}
QString NewsEngine::language() const {return QSettings().value("edition/language","en").toString();}
static bool sourceEnabled(const NewsSource &s,const QStringList &disabled,const QStringList &enabled){
 return s.optional?enabled.contains(s.name):!disabled.contains(s.name);
}
QString NewsEngine::editionCountry() const {
 const auto old=region();
 return QSettings().value("edition/country",old=="Germany"?"DE":old=="World"?"world":"GB").toString();
}
QStringList NewsEngine::preferredLanguages() const {
 return QSettings().value("edition/preferredLanguages",QStringList{language()}).toStringList();
}
bool NewsEngine::restrictLanguages() const {return QSettings().value("edition/restrictLanguages",false).toBool();}
void NewsEngine::setEditionCountry(const QString &value){
 if(value!="world"){
  bool known=false;for(const auto &s:allSources())if(s.country==value){known=true;break;}if(!known)return;
 }
 QSettings settings;settings.setValue("edition/country",value);
 settings.setValue("edition/region",value=="GB"?"UK":value=="DE"?"Germany":"World");
 emit changed();
}
void NewsEngine::setPreferredLanguage(const QString &value,bool enabled){
 if(!QRegularExpression("^[a-z]{2,3}$").match(value).hasMatch())return;
 auto list=preferredLanguages();if(enabled&&!list.contains(value))list.append(value);
 if(!enabled&&list.size()>1)list.removeAll(value);
 QSettings().setValue("edition/preferredLanguages",list);emit changed();
}
void NewsEngine::setRestrictLanguages(bool enabled){QSettings().setValue("edition/restrictLanguages",enabled);emit changed();}
static bool localSource(const NewsSource &s,const QString &country,const QString &region){
 if(country=="world")return s.region=="World";
 if(s.country!=country)return false;
 if(country=="GB"&&region!="UK")return s.region==region;
 return true;
}
static bool sourceActive(const NewsSource &s,const QString &region,const QString &country,const QStringList &languages,bool restrict,const QStringList &disabled,const QStringList &enabled){
 if(!sourceEnabled(s,disabled,enabled))return false;
 if(s.optional)return !restrict||languages.contains(s.language);
 return languages.contains(s.language)&&(s.region=="World"||localSource(s,country,region)||(s.country=="GB"&&s.region=="UK")||s.country=="DE");
}
QVariantList NewsEngine::feedHealth() const {
 QVariantList result;
 QHash<QString,QVariantMap> stored;QHash<QString,QString> urls;
 for(const auto &source:allSources())urls.insert(source.name,source.url);
 QSqlQuery q("SELECT name,url,attempt,success,state,http,reason,articles FROM feed_health");
 while(q.next())stored.insert(q.value(0).toString(),QVariantMap{{"url",q.value(1)},{"attempt",q.value(2)},{"success",q.value(3)},{"state",q.value(4)},{"http",q.value(5)},{"reason",q.value(6)},{"articles",q.value(7)}});
 for(const auto &entry:sources()){
  auto row=entry.toMap();if(!row.value("enabled").toBool())continue;
  const auto name=row.value("name").toString();
  auto health=stored.value(name);
  // URL changes invalidate diagnostics; never show old endpoint failures as current.
  if(urls.value(name)!=health.value("url").toString())health.clear();
  row.insert("state",liveFeedStates.value(name,health.value("state","unknown").toString()));
  for(const auto &key:QStringList{"attempt","success","http","reason","articles"})row.insert(key,health.value(key));
  if(liveFeedStates.contains(name)){row.insert("reason",QString());row.insert("http",0);}
  row.remove("feedUrl");row.remove("url");result.append(row);
 }
 return result;
}
QString NewsEngine::refreshSummary() const {
 if(feedTotal==0&&!discoveryAttempted)return QString();
 auto value=
//% "%1 successful · %2 failed · %3 pending"
qtTrId("current-health-summary").arg(feedSuccesses).arg(feedFailures).arg(qMax(0,feedTotal-feedSuccesses-feedFailures));
 if(discoveryAttempted&&discoveryFailed)value+=" · "+
//% "News discovery failed"
qtTrId("current-health-discovery-failed");
 return value;
}
void NewsEngine::recordFeedHealth(const NewsSource &feed,const QString &state,int http,const QString &reason,int articles){
 const auto now=QDateTime::currentMSecsSinceEpoch()/1000;
 if(state=="loading"||state=="retrying"){
  liveFeedStates.insert(feed.name,state);
  QSqlQuery q;q.prepare("INSERT OR IGNORE INTO feed_health(name,url,attempt,success,state,http,reason,articles) VALUES(?,?,0,0,'unknown',0,'',0)");q.addBindValue(feed.name);q.addBindValue(feed.url);q.exec();
  q.prepare("UPDATE feed_health SET attempt=?, success=CASE WHEN url=? THEN success ELSE 0 END,state=CASE WHEN url=? THEN state ELSE 'unknown' END,http=CASE WHEN url=? THEN http ELSE 0 END,reason=CASE WHEN url=? THEN reason ELSE '' END,articles=CASE WHEN url=? THEN articles ELSE 0 END,url=? WHERE name=?");
  q.addBindValue(now);for(int i=0;i<6;++i)q.addBindValue(feed.url);q.addBindValue(feed.name);q.exec();
 }else{
  liveFeedStates.remove(feed.name);
  if(state=="ok")++feedSuccesses;else ++feedFailures;
  QSqlQuery q;q.prepare("UPDATE feed_health SET success=CASE WHEN ?='ok' THEN ? ELSE success END,state=?,http=?,reason=?,articles=? WHERE name=? AND url=?");
  q.addBindValue(state);q.addBindValue(now);q.addBindValue(state);q.addBindValue(http);q.addBindValue(reason);q.addBindValue(articles);q.addBindValue(feed.name);q.addBindValue(feed.url);q.exec();
 }
 emit feedHealthChanged();
}

QVariantList NewsEngine::sources() const {
 QVariantList result;const auto disabled=QSettings().value("disabledSources").toStringList();const auto enabled=QSettings().value("enabledOptionalSources").toStringList();
 QSet<QString> customNames;for(const auto &entry:QSettings().value("customFeeds").toList())customNames.insert(entry.toMap().value("name").toString());
 const auto selectedRegion=region(), selectedCountry=editionCountry();const auto langs=preferredLanguages();const bool restrict=restrictLanguages();
 for(const auto &s:allSources())result.append(QVariantMap{{"name",s.name},{"custom",customNames.contains(s.name)},{"url",customNames.contains(s.name)?s.url:QString()},{"region",s.region},{"language",s.language},{"country",s.country},{"category",s.category},{"enabled",sourceEnabled(s,disabled,enabled)},{"active",sourceActive(s,selectedRegion,selectedCountry,langs,restrict,disabled,enabled)}});
 return result;
}
void NewsEngine::setRegion(const QString &v){
 const QStringList allowed={"UK","Yorkshire","Scotland","Wales","Northern Ireland","North West","London","Germany","World"};
 if(!allowed.contains(v))return;
 QSettings settings;settings.setValue("edition/region",v);settings.setValue("edition/country",v=="Germany"?"DE":v=="World"?"world":"GB");emit changed();
}
void NewsEngine::setLanguage(const QString &v){
 if(v!="en"&&v!="de")return;
 const auto langs=preferredLanguages();const auto country=editionCountry(),local=region();QSettings settings;settings.setValue("edition/preferredLanguages",langs);settings.setValue("edition/country",country);settings.setValue("edition/region",local);settings.setValue("edition/language",v);emit changed();
}
void NewsEngine::setSourceEnabled(const QString &name,bool enabled){
 bool known=false,optional=false;for(const auto &s:allSources())if(s.name==name){known=true;optional=s.optional;break;}if(!known)return;
 if(optional){QSettings settings;auto list=settings.value("enabledOptionalSources").toStringList();list.removeAll(name);if(enabled)list.append(name);settings.setValue("enabledOptionalSources",list);emit changed();return;}
 QSettings settings;auto list=settings.value("disabledSources").toStringList();list.removeAll(name);if(!enabled)list.append(name);settings.setValue("disabledSources",list);emit changed();
}
QStringList NewsEngine::topics() const {return QSettings().value("following/topics").toStringList();}
QStringList NewsEngine::followedSources() const {return QSettings().value("following/sources").toStringList();}
void NewsEngine::followTopic(const QString &topic){
 auto t=topic.simplified().toCaseFolded().left(120);auto list=topics();if(t.isEmpty()||list.contains(t)||list.size()>=100)return;
 list.append(t);QSettings().setValue("following/topics",list);emit changed();
}
void NewsEngine::unfollowTopic(const QString &topic){auto list=topics();list.removeAll(topic);QSettings().setValue("following/topics",list);emit changed();}
void NewsEngine::followSource(const QString &source,bool enabled){
 bool known=false;for(const auto &s:allSources())if(publisherOf(s.name)==source){known=true;break;}if(!known){QSqlQuery q("SELECT source FROM articles WHERE source LIKE 'GDELT:%'");while(q.next())if(publisherOf(q.value(0).toString())==source){known=true;break;}}if(!known&&enabled)return;
 auto list=followedSources();list.removeAll(source);if(enabled)list.append(source);QSettings().setValue("following/sources",list);emit changed();
}
bool NewsEngine::discoveryEnabled() const {return QSettings().value("discovery/enabled",false).toBool();}
void NewsEngine::setDiscoveryEnabled(bool enabled){QSettings().setValue("discovery/enabled",enabled);emit changed();}
static bool discoverySource(const QString &source,const QString &language,bool enabled){return enabled&&source.startsWith("GDELT:"+language+":");}
QVariantList NewsEngine::search(const QString &query) const {
 QVariantList result;const auto term=query.simplified();if(term.isEmpty())return result;
 QSet<QString> allowed;const auto disabled=QSettings().value("disabledSources").toStringList();const auto enabled=QSettings().value("enabledOptionalSources").toStringList();
 const auto selectedRegion=region(),selectedCountry=editionCountry();const auto langs=preferredLanguages();const bool restrict=restrictLanguages();
 for(const auto &s:allSources())if(sourceActive(s,selectedRegion,selectedCountry,langs,restrict,disabled,enabled))allowed.insert(s.name);
 QSqlQuery q("SELECT articles.url,title,source,published,saved,article_content.summary FROM articles LEFT JOIN article_content USING(url) ORDER BY published DESC");
 while(q.next()&&result.size()<200){
 if(!allowed.contains(q.value(2).toString())&&!discoverySource(q.value(2).toString(),language(),discoveryEnabled()&&(!restrictLanguages()||preferredLanguages().contains(language()))))continue;
 if(!q.value(1).toString().contains(term,Qt::CaseInsensitive)&&!q.value(2).toString().contains(term,Qt::CaseInsensitive))continue;
 result.append(QVariantMap{{"url",q.value(0)},{"title",q.value(1)},{"source",q.value(2).toString().startsWith("GDELT:")?publisherOf(q.value(2).toString()):q.value(2).toString()},{"publisher",publisherOf(q.value(2).toString())},{"published",q.value(3)},{"saved",q.value(4)},{"summary",q.value(5).toString().simplified().left(320)}});
 }return result;
}
QObject *NewsEngine::modelManager() const {
#ifdef CURRENT_WITH_E5
 return modelManagerObject;
#else
 return nullptr;
#endif
}
void NewsEngine::removeNeuralModel(){
#ifdef CURRENT_WITH_E5
 if(!modelManagerObject||modelManagerObject->busy())return;
 semanticIdle.stop();semanticTimer.stop();
 if(!semanticWorker.stop()){semanticBroken=true;semanticReady=false;vectors.clear();emit changed();return;}
 semanticReady=false;vectors.clear();inFlight.clear();failed.clear();
 modelManagerObject->removeFiles();semanticBroken=false;emit changed();
#endif
}
bool NewsEngine::neuralAvailable() const {
#ifdef CURRENT_WITH_E5
 return semanticEnabled;
#else
 return false;
#endif
}
bool NewsEngine::neuralRecommendations() const {return neuralAvailable()&&QSettings().value("neural/recommendations",!qgetenv("CURRENT_DEV_ROOT").isEmpty()).toBool();}
bool NewsEngine::neuralCoverage() const {return neuralAvailable()&&QSettings().value("neural/coverage",!qgetenv("CURRENT_DEV_ROOT").isEmpty()).toBool();}
QString NewsEngine::neuralStatus() const {
#ifdef CURRENT_WITH_E5
 if(semanticBroken)return
//% "Intelligence unavailable — keyword fallback"
qtTrId("current-neural-fallback");
 if(!neuralRecommendations()&&!neuralCoverage())return
//% "Intelligence disabled"
qtTrId("current-neural-disabled");
 if(!inFlight.isEmpty())return
//% "Analysing headlines locally"
qtTrId("current-neural-processing");
 if(semanticWorker.isRunning()&&!semanticWorker.isReady())return
//% "Starting local intelligence"
qtTrId("current-neural-starting");
 return
//% "Enabled — ready when needed"
qtTrId("current-neural-standby");
#else
 return
//% "Intelligence disabled"
qtTrId("current-neural-disabled");
#endif
}
QString NewsEngine::applicationVersion() const {
#ifdef CURRENT_WITH_E5
 return "0.2.0-14";
#else
 return "0.1.7-4";
#endif
}
void NewsEngine::setNeuralRecommendations(bool enabled){
 if(!neuralAvailable())return;
 QSettings().setValue("neural/recommendations",enabled);
#ifdef CURRENT_WITH_E5
 applyNeuralPreferences();
#endif
 emit changed();
}
void NewsEngine::setNeuralCoverage(bool enabled){
 if(!neuralAvailable())return;
 QSettings().setValue("neural/coverage",enabled);
#ifdef CURRENT_WITH_E5
 applyNeuralPreferences();
#endif
 emit changed();
}
void NewsEngine::clearNeuralCache(){
#ifdef CURRENT_WITH_E5
 if(neuralAvailable())resetSemantic();
#endif
 emit changed();
}
bool NewsEngine::autoLoadArticles() const {return QSettings().value("reader/autoLoad",false).toBool();}
int NewsEngine::readingSize() const {return qBound(0,QSettings().value("reader/fontSize",1).toInt(),2);}
bool NewsEngine::hideRead() const {return QSettings().value("reader/hideRead",false).toBool();}
void NewsEngine::setAutoLoadArticles(bool enabled){QSettings().setValue("reader/autoLoad",enabled);emit readingPreferencesChanged();}
void NewsEngine::setReadingSize(int size){QSettings().setValue("reader/fontSize",qBound(0,size,2));emit readingPreferencesChanged();}
void NewsEngine::setHideRead(bool enabled){QSettings().setValue("reader/hideRead",enabled);emit changed();}
QVariantList NewsEngine::articles() const {
 if(!articleCacheValid){articleCache=buildArticles();articleCacheValid=true;}
 return articleCache;
}
QVariantList NewsEngine::buildArticles() const {
 QElapsedTimer elapsed;elapsed.start();
 QVariantList result; QHash<QString,double> weights; const auto now=(QDateTime::currentMSecsSinceEpoch()/1000); QSqlQuery q("SELECT interests.word,weight,updated FROM interests LEFT JOIN interest_times USING(word)");
 while(q.next()) weights.insert(q.value(0).toString(),Ranking::decay(q.value(1).toDouble(),q.value(2).isNull()?0.0:(now-q.value(2).toLongLong())/86400.0));
 QSqlQuery a(mode=="saved"?"SELECT articles.url,title,source,published,saved,opened.opened,article_content.summary FROM articles LEFT JOIN opened ON articles.url=opened.url LEFT JOIN article_content ON articles.url=article_content.url WHERE saved=1 ORDER BY published DESC":"SELECT articles.url,title,source,published,saved,opened.opened,article_content.summary FROM articles LEFT JOIN opened ON articles.url=opened.url LEFT JOIN article_content ON articles.url=article_content.url ORDER BY published DESC");
 const auto disabled=QSettings().value("disabledSources").toStringList();const auto enabled=QSettings().value("enabledOptionalSources").toStringList();QSet<QString> allowed,local;
 const auto selectedRegion=region(), selectedCountry=editionCountry();const auto selectedLanguages=preferredLanguages();const bool restrict=restrictLanguages();
 for(const auto &s:allSources())if(sourceActive(s,selectedRegion,selectedCountry,selectedLanguages,restrict,disabled,enabled)){allowed.insert(s.name);if(localSource(s,selectedCountry,selectedRegion))local.insert(s.name);}
 const auto followed=followedSources();const auto terms=topics();
#ifdef CURRENT_WITH_E5
 const bool useNeuralRanking=mode=="personal"&&semanticReady&&neuralRecommendations();
 const auto history=useNeuralRanking?semanticHistory():std::vector<Semantic::Example>{};
#endif
 const bool excludeRead=hideRead()&&mode!="saved";
 const auto editionLanguage=language();const bool discovery=discoveryEnabled()&&(!restrict||selectedLanguages.contains(editionLanguage));
 while(a.next()){
  if(excludeRead&&!a.value(5).isNull()&&!a.value(4).toBool())continue;
  if(mode=="saved"&&!a.value(4).toBool())continue;
  if(mode!="saved"&&!allowed.contains(a.value(2).toString())&&!discoverySource(a.value(2).toString(),editionLanguage,discovery))continue;
  if(mode=="local"&&!local.contains(a.value(2).toString()))continue;
  if(mode=="following"){
   bool matches=followed.contains(publisherOf(a.value(2).toString()));
   for(const auto &t:terms)if(a.value(1).toString().contains(t,Qt::CaseInsensitive)){matches=true;break;}
   if(!matches)continue;
  }
  if(mode!="saved"&&result.size()>=1500)break;
  double score=0;auto tokens=words(a.value(1).toString());
  QStringList reasons;
  for(const auto &w:tokens){score+=weights.value(w);if(weights.value(w)>0.5)reasons.append(w);}
  std::sort(reasons.begin(),reasons.end(),[&](const QString &x,const QString &y){return weights.value(x)==weights.value(y)?x<y:weights.value(x)>weights.value(y);});
  while(reasons.size()>3)reasons.removeLast();

  double semanticBoost=0;
#ifdef CURRENT_WITH_E5
  if(useNeuralRanking){auto it=vectors.constFind(a.value(1).toString());if(it!=vectors.constEnd())semanticBoost=Semantic::maxRankingContribution*Semantic::relevance(it.value(),history);}
#endif
  double age=qMax<qint64>(0,now-a.value(3).toLongLong())/3600.0;
  result.append(QVariantMap{{"url",a.value(0)},{"title",a.value(1)},{"source",a.value(2).toString().startsWith("GDELT:")?publisherOf(a.value(2).toString()):a.value(2).toString()},{"publisher",publisherOf(a.value(2).toString())},{"published",a.value(3)},{"saved",a.value(4)},{"score",Ranking::score(score,tokens.size(),age,!a.value(5).isNull())+semanticBoost},{"reasons",reasons},{"affinity",score/qMax(1,tokens.size())+semanticBoost},{"semanticBoost",semanticBoost},{"read",!a.value(5).isNull()},{"summary",a.value(6).toString().simplified().left(320)}});
 }
 if(mode=="personal")std::stable_sort(result.begin(),result.end(),[](const QVariant &a,const QVariant &b){return a.toMap().value("score").toDouble()>b.toMap().value("score").toDouble();});
 if(mode=="saved"||mode=="following")return result;
 // Group against a fixed representative, not a transitive chain of loosely related stories.
 struct Group { QVariantMap lead; QSet<QString> tokens; QVariantList coverage; QSet<QString> publishers;
#ifdef CURRENT_WITH_E5
 QSet<QString> numbers; QString title; int semanticCoverageCount=0;
#endif
 };
 QVector<Group> groups;
#ifdef CURRENT_WITH_E5
 const bool neuralCoverageEnabled=neuralCoverage();
 int semanticMerges=0;
#endif
 for(const auto &entry:result){
  auto row=entry.toMap(); auto tokens=words(row.value("title").toString());
  const auto publisher=publisherOf(row.value("source").toString());
  int match=-1;
#ifdef CURRENT_WITH_E5
  bool semanticMatchUsed=false;
  const auto title=row.value("title").toString();
  const auto numbers=storyNumbers(title);
  const auto left=vectors.constFind(title);
#endif
  for(int i=0;i<groups.size();++i){
   const auto &g=groups.at(i);
   double hours=(row.value("published").toLongLong()-g.lead.value("published").toLongLong())/3600.0;
   if(Stories::sameEvent(tokens,g.tokens,hours)){match=i;break;}
#ifdef CURRENT_WITH_E5
   if(neuralCoverageEnabled&&semanticReady&&!semanticBroken&&left!=vectors.constEnd()&&Stories::semanticCandidate(tokens,g.tokens,numbers,g.numbers,hours,publisher!=publisherOf(g.lead.value("source").toString()))){
    auto right=vectors.constFind(g.title);
    if(right!=vectors.constEnd()&&Stories::semanticMatch(Semantic::cosine(left.value(),right.value()))){match=i;++semanticMerges;semanticMatchUsed=true;break;}
   }
#endif
  }
  if(match<0){Group g;g.lead=row;g.tokens=tokens;g.coverage.append(row);g.publishers.insert(publisher);
#ifdef CURRENT_WITH_E5
   g.numbers=numbers;g.title=title;
#endif
   groups.append(g);}
  else {auto &g=groups[match];g.coverage.append(row);g.publishers.insert(publisher);
#ifdef CURRENT_WITH_E5
   if(semanticMatchUsed)++g.semanticCoverageCount;
#endif
  }
 }
 #ifdef CURRENT_WITH_E5
 if(semanticMerges>0)qInfo()<<"Current: semantic coverage merges"<<semanticMerges;
#endif
 QVariantList candidates;
 for(auto &g:groups){
#ifdef CURRENT_WITH_E5
  g.lead.insert("semanticCoverageCount",g.semanticCoverageCount);
#endif
  g.lead.insert("coverage",g.coverage);g.lead.insert("publisherCount",g.publishers.size());candidates.append(g.lead);}
 if(mode=="headlines")std::stable_sort(candidates.begin(),candidates.end(),[now](const QVariant &x,const QVariant &y){
  auto importance=[now](const QVariant &v){auto m=v.toMap();double hours=qMax<qint64>(0,now-m.value("published").toLongLong())/3600.0;return 2.0*std::log(1.0+m.value("publisherCount").toInt())+2.0*std::exp(-hours/24.0);};return importance(x)>importance(y);
 });
 if(mode!="personal")return candidates;
 QVariantList diversified; QString previous;int run=0;
 while(!candidates.isEmpty()){
  int chosen=-1;
  // Reserve roughly one in seven positions for fresh, neutral-interest discoveries.
  if(Stories::discoverySlot(diversified.size())){
   qint64 newest=-1;
   for(int i=0;i<candidates.size();++i){auto m=candidates.at(i).toMap();if(std::abs(m.value("affinity").toDouble())>0.5)continue;if(run>=2&&publisherOf(m.value("source").toString())==previous)continue;auto ts=m.value("published").toLongLong();if(ts>newest){newest=ts;chosen=i;}}
  }
  bool discovery=chosen>=0;
  if(chosen<0)for(int i=0;i<candidates.size();++i){if(run<2||publisherOf(candidates.at(i).toMap().value("source").toString())!=previous){chosen=i;break;}}
  if(chosen<0)chosen=0;
  auto row=candidates.takeAt(chosen).toMap();row.insert("discovery",discovery);
  auto publisher=publisherOf(row.value("source").toString());if(publisher==previous)++run;else{previous=publisher;run=1;}diversified.append(row);
 }
 if(elapsed.elapsed()>100)qInfo()<<"Current: article model rebuild ms"<<elapsed.elapsed()<<"rows"<<diversified.size();
 return diversified;
}
QVariantList NewsEngine::interests() const {
 QVariantList result;const auto now=(QDateTime::currentMSecsSinceEpoch()/1000);
 QSqlQuery q("SELECT interests.word,weight,updated FROM interests LEFT JOIN interest_times USING(word)");
 while(q.next()){double w=Ranking::decay(q.value(1).toDouble(),q.value(2).isNull()?0.0:(now-q.value(2).toLongLong())/86400.0);if(std::abs(w)>=0.1)result.append(QVariantMap{{"word",q.value(0)},{"weight",w}});}
 std::sort(result.begin(),result.end(),[](const QVariant &a,const QVariant &b){return std::abs(a.toMap().value("weight").toDouble())>std::abs(b.toMap().value("weight").toDouble());});
 return result;
}
void NewsEngine::removeInterest(const QString &word){
 if(!db.transaction())return;
 QSqlQuery q;q.prepare("DELETE FROM interests WHERE word=?");q.addBindValue(word);if(!q.exec()){db.rollback();return;}q.prepare("DELETE FROM interest_times WHERE word=?");q.addBindValue(word);if(!q.exec()){db.rollback();return;}
 QSqlQuery events("SELECT url,title FROM semantic_events");QStringList remove;while(events.next())if(words(events.value(1).toString()).contains(word))remove.append(events.value(0).toString());events.finish();for(const auto &url:remove){QSqlQuery del;del.prepare("DELETE FROM semantic_events WHERE url=?");del.addBindValue(url);if(!del.exec()){db.rollback();return;}}db.commit();emit changed();
}
void NewsEngine::selectMode(const QString &m){mode=m;
#ifdef CURRENT_WITH_E5
 scheduleSemantic();
#endif
 emit changed();}
void NewsEngine::feedback(const QString &url,int weight){
 if(weight!=1&&weight!=6&&weight!=-6)return;
 QSqlQuery q;q.prepare("SELECT title FROM articles WHERE url=?");q.addBindValue(url);if(!q.exec()||!q.next())return;
 const auto headline=q.value(0).toString();auto tokens=words(headline); q.finish();
 if(!db.transaction())return;
 const auto now=(QDateTime::currentMSecsSinceEpoch()/1000);
 if(weight==1){ QSqlQuery o; o.prepare("INSERT OR IGNORE INTO opened(url,opened) VALUES(?,?)"); o.addBindValue(url);o.addBindValue(now);if(!o.exec()||o.numRowsAffected()!=1){db.rollback();return;} }
 for(const auto &w:tokens){
 QSqlQuery i;i.prepare("INSERT OR IGNORE INTO interests(word,weight) VALUES(?,0)");i.addBindValue(w);i.exec();
 QSqlQuery old;old.prepare("SELECT weight,updated FROM interests LEFT JOIN interest_times USING(word) WHERE word=?");old.addBindValue(w);if(!old.exec()||!old.next()){db.rollback();return;}
 double decayed=Ranking::decay(old.value(0).toDouble(),old.value(1).isNull()?0.0:(now-old.value(1).toLongLong())/86400.0);old.finish();
 QSqlQuery u;u.prepare("UPDATE interests SET weight=? WHERE word=?");u.addBindValue(Ranking::update(decayed,weight));u.addBindValue(w);if(!u.exec()){db.rollback();return;}
 QSqlQuery t;t.prepare("INSERT OR REPLACE INTO interest_times(word,updated) VALUES(?,?)");t.addBindValue(w);t.addBindValue(now);if(!t.exec()){db.rollback();return;}
 }
 QSqlQuery previous;previous.prepare("SELECT weight,updated FROM semantic_events WHERE url=?");previous.addBindValue(url);
 if(!previous.exec()){db.rollback();return;}
 double prior=0;if(previous.next())prior=Ranking::decay(previous.value(0).toDouble(),(now-previous.value(1).toLongLong())/86400.0);previous.finish();
 QSqlQuery event;event.prepare("INSERT OR REPLACE INTO semantic_events(url,title,weight,updated) VALUES(?,?,?,?)");event.addBindValue(url);event.addBindValue(headline);event.addBindValue(Ranking::update(prior,weight));event.addBindValue(now);
 if(!event.exec()||!event.exec("DELETE FROM semantic_events WHERE url IN (SELECT url FROM semantic_events ORDER BY updated DESC,url LIMIT -1 OFFSET 200)")){db.rollback();return;}
 if(!db.commit())return;
#ifdef CURRENT_WITH_E5
 scheduleSemantic();
#endif
 emit changed();
}
QVariantMap NewsEngine::articleDetails(const QString &url) const {
 QSqlQuery q;q.prepare("SELECT articles.title,articles.source,articles.published,articles.saved,article_content.summary,article_content.body,article_content.author,publisher_text.body FROM articles LEFT JOIN article_content USING(url) LEFT JOIN publisher_text USING(url) WHERE articles.url=?");q.addBindValue(url);
 if(!q.exec()||!q.next())return {};
 return QVariantMap{{"title",q.value(0)},{"source",q.value(1).toString().startsWith("GDELT:")?publisherOf(q.value(1).toString()):q.value(1).toString()},{"published",QDateTime::fromMSecsSinceEpoch(q.value(2).toLongLong()*1000).toLocalTime().toString(Qt::DefaultLocaleShortDate)},{"saved",q.value(3).toBool()},{"summary",q.value(4).toString()},{"body",q.value(5).toString()},{"author",q.value(6).toString()},{"publisherBody",q.value(7).toString()}};
}

static QString extractPublisherText(QString html){
 html.remove(QRegularExpression("<!--[\\s\\S]*?-->"));
 html.remove(QRegularExpression("<(script|style|iframe|object|nav|footer|aside|form|header)\\b[^>]*>[\\s\\S]*?</\\1\\s*>",QRegularExpression::CaseInsensitiveOption));
 const QRegularExpression container("<(article|main)\\b[^>]*>([\\s\\S]*?)</\\1\\s*>",QRegularExpression::CaseInsensitiveOption);
 const QRegularExpression paragraph("<p\\b[^>]*>([\\s\\S]*?)</p\\s*>",QRegularExpression::CaseInsensitiveOption);
 QString best;
 auto sections=container.globalMatch(html);
 while(sections.hasNext()){
  const auto section=sections.next().captured(2);
  QStringList paragraphs; auto matches=paragraph.globalMatch(section);
  while(matches.hasNext() && paragraphs.size()<400){
   const auto text=feedText(matches.next().captured(1)).simplified();
   if(text.size()>=40 && !paragraphs.contains(text))paragraphs.append(text);
  }
  const auto candidate=paragraphs.join("\n\n");
  if(paragraphs.size()>=2 && candidate.size()>best.size())best=candidate;
 }
 return best.size()>=240?best.left(64000):QString();
}
void NewsEngine::fetchArticle(const QString &url){
 if(readerPending.contains(url))return;
 const auto details=articleDetails(url);
 if(details.isEmpty()||!details.value("publisherBody").toString().isEmpty()){emit articleFetchFinished(url,!details.isEmpty());return;}
 if(readerPending.size()>=2){emit articleFetchFinished(url,false);return;}
 const QUrl target(url);
 if(!target.isValid()||target.scheme()!="https"||target.host().isEmpty()||!target.userInfo().isEmpty()||(target.port()!=-1&&target.port()!=443)){
  emit articleFetchFinished(url,false);return;
 }
 readerPending.insert(url);
 fetchArticleHop(url,target,0);
}
void NewsEngine::fetchArticleHop(const QString &key,const QUrl &target,int redirects){
 QNetworkRequest request(target);
 request.setRawHeader("User-Agent","Current/0.1.0 (Sailfish news reader)");
 request.setRawHeader("Accept","text/html,application/xhtml+xml");
 request.setAttribute(QNetworkRequest::CookieLoadControlAttribute,QNetworkRequest::Manual);
 request.setAttribute(QNetworkRequest::CookieSaveControlAttribute,QNetworkRequest::Manual);
 auto reply=readerNetwork.get(request);
 QTimer::singleShot(15000,reply,[reply](){if(reply->isRunning())reply->abort();});
 connect(reply,&QNetworkReply::downloadProgress,reply,[reply](qint64 received,qint64 total){if(received>2*1024*1024||total>2*1024*1024)reply->abort();});
 connect(reply,&QNetworkReply::finished,this,[this,reply,key,target,redirects](){
  const int status=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
  const QUrl redirect=reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();
  if(reply->error()==QNetworkReply::NoError&&status>=300&&status<400&&!redirect.isEmpty()&&redirects<3){
   const QUrl next=target.resolved(redirect);
   if(next.isValid()&&next.scheme()=="https"&&next.host().compare(target.host(),Qt::CaseInsensitive)==0&&next.userInfo().isEmpty()&&(next.port()==-1||next.port()==443)){
    reply->deleteLater();fetchArticleHop(key,next,redirects+1);return;
   }
  }
  bool ok=false;
  const auto type=reply->header(QNetworkRequest::ContentTypeHeader).toString().toLower();
  if(reply->error()==QNetworkReply::NoError&&status==200&&(type.startsWith("text/html")||type.startsWith("application/xhtml+xml"))){
   const auto bytes=reply->readAll();
   if(bytes.size()<=2*1024*1024){
    const auto body=extractPublisherText(QTextCodec::codecForHtml(bytes,QTextCodec::codecForName("UTF-8"))->toUnicode(bytes));
    if(!body.isEmpty()){
     QSqlQuery q;q.prepare("INSERT OR REPLACE INTO publisher_text(url,body) SELECT url,? FROM articles WHERE url=?");q.addBindValue(body);q.addBindValue(key);ok=q.exec()&&q.numRowsAffected()>0;
    }
   }
  }
  reply->deleteLater();readerPending.remove(key);emit articleFetchFinished(key,ok);
 });
}

void NewsEngine::save(const QString &url){QSqlQuery q;q.prepare("UPDATE articles SET saved=1-saved WHERE url=?");q.addBindValue(url);q.exec();emit changed();}
void NewsEngine::resetLearning(){if(!db.transaction())return; QSqlQuery q; if(!q.exec("DELETE FROM interests")||!q.exec("DELETE FROM interest_times")||!q.exec("DELETE FROM opened")||!q.exec("DELETE FROM semantic_events")){db.rollback();return;} if(!db.commit())return;
#ifdef CURRENT_WITH_E5
 resetSemantic();
#endif
 emit changed();}
bool NewsEngine::hasPublication(const QString &name) const {
 for(const auto &s:allSources())if(s.name==name)return true;
 return false;
}
QVariantList NewsEngine::publicationArticles(const QString &name) const {
 QVariantList result;
 if(!hasPublication(name))return result;
 QSqlQuery q;
 q.prepare("SELECT articles.url,title,source,published,saved,opened.opened,article_content.summary FROM articles LEFT JOIN opened ON articles.url=opened.url LEFT JOIN article_content ON articles.url=article_content.url WHERE source=? ORDER BY published DESC,articles.url");
 q.addBindValue(name);if(!q.exec())return result;
 const bool excludeRead=hideRead();
 while(q.next()){
  if(excludeRead&&!q.value(5).isNull()&&!q.value(4).toBool())continue;
  result.append(QVariantMap{{"url",q.value(0)},{"title",q.value(1)},{"source",q.value(2)},{"publisher",publisherOf(q.value(2).toString())},{"published",q.value(3)},{"saved",q.value(4)},{"read",!q.value(5).isNull()},{"summary",q.value(6).toString().simplified().left(320)}});
 }
 return result;
}
void NewsEngine::refreshPublication(const QString &name){
 if(name.isEmpty()||!hasPublication(name))return;
 beginRefresh(false,name);
}

void NewsEngine::refresh(){beginRefresh(false);}
void NewsEngine::startupRefresh(){if(!refreshStarted)beginRefresh(true);}
void NewsEngine::beginRefresh(bool startup,const QString &publication){
 if(busy()||customValidating||!db.isOpen())return;
 refreshStarted=true;feedAttempts.clear();liveFeedStates.clear();feedSuccesses=0;feedFailures=0;feedTotal=0;discoveryAttempted=false;discoveryFailed=false;
 qInfo()<<"Current: refresh START"<<(startup?"startup":publication.isEmpty()?"manual":"publication")<<publication;
 imageAttempted.clear();
 QList<NewsSource> feeds;const auto disabled=QSettings().value("disabledSources").toStringList();const auto enabled=QSettings().value("enabledOptionalSources").toStringList();const auto selectedRegion=region(),selectedCountry=editionCountry();const auto langs=preferredLanguages();const bool restrict=restrictLanguages();for(const auto &s:allSources())if(publication.isEmpty()?sourceActive(s,selectedRegion,selectedCountry,langs,restrict,disabled,enabled):(s.name==publication&&sourceEnabled(s,disabled,enabled)))feeds.append(s);
 const bool discover=publication.isEmpty()&&discoveryEnabled()&&(!restrictLanguages()||preferredLanguages().contains(language()))&&(QDateTime::currentMSecsSinceEpoch()/1000)-QSettings().value("discovery/lastAttempt",0).toLongLong()>=900;
 feedTotal=feeds.size();discoveryAttempted=discover;
 if(feeds.isEmpty()&&!discover){emit feedHealthChanged();message=
//% "No enabled feeds due for refresh"
qtTrId("current-no-enabled-feeds-due-for-refresh");emit refreshStateChanged();return;}
 pending=feeds.size()+(discover?1:0);message=
//% "Refreshing"
qtTrId("current-refreshing");emit refreshStateChanged();emit feedHealthChanged();
 if(discover)refreshDiscovery();
 queuedFeeds=feeds;
 activeFeeds=0;
 pumpFeeds();
}
void NewsEngine::pumpFeeds(){
 while(activeFeeds<4&&!queuedFeeds.isEmpty()){
 const auto feed=queuedFeeds.takeFirst();
 ++activeFeeds;
 recordFeedHealth(feed,"loading",0,QString(),0);
 fetchFeedHop(feed,QUrl(feed.url),0,QSet<QUrl>());
 }
}

void NewsEngine::fetchFeedHop(const NewsSource &feed,const QUrl &target,int hops,QSet<QUrl> visited){
 visited.insert(target.adjusted(QUrl::RemoveFragment));
 QNetworkRequest request{target};
 request.setRawHeader("User-Agent","Current/0.1.0 (Sailfish news reader)");
 // Qt 5.6: validate each redirect explicitly before issuing another request.
 auto reply=network.get(request);
 QTimer::singleShot(30000,reply,[reply](){if(reply->isRunning()){reply->setProperty("currentTimeout",true);reply->abort();}});
 connect(reply,&QNetworkReply::downloadProgress,reply,[reply](qint64 received,qint64){if(received>4*1024*1024){reply->setProperty("currentOversize",true);reply->abort();}});
 connect(reply,&QNetworkReply::finished,this,[this,reply,feed,target,hops,visited](){
 QElapsedTimer elapsed;elapsed.start();
 const int status=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
 const auto redirect=reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();
 if(reply->error()==QNetworkReply::NoError && (status==301||status==302||status==303||status==307||status==308)){
 const auto next=SafeNetwork::feedRedirect(QUrl(feed.url),target,redirect,hops,visited);
 if(!next.isEmpty()){
 qInfo()<<"Current: feed REDIRECT"<<feed.name<<"HTTP"<<status<<"target host"<<next.host();
 reply->deleteLater();fetchFeedHop(feed,next,hops+1,visited);return;
 }
 }
 const auto error=reply->error();
 const bool oversize=reply->property("currentOversize").toBool()||reply->bytesAvailable()>4*1024*1024;
 const bool temporary=!oversize&&(status==408||status==429||status==500||status==502||status==503||status==504||
  (status==0&&(reply->property("currentTimeout").toBool()||error==QNetworkReply::TimeoutError||error==QNetworkReply::TemporaryNetworkFailureError||error==QNetworkReply::RemoteHostClosedError||error==QNetworkReply::HostNotFoundError||error==QNetworkReply::ConnectionRefusedError||error==QNetworkReply::NetworkSessionFailedError)));
 const int attempt=feedAttempts.value(feed.name,0);
 if(temporary&&attempt<2){
  qint64 delay=attempt==0?3000:10000;
  const auto retryAfter=reply->rawHeader("Retry-After").trimmed();
  bool numeric=false;const qint64 seconds=retryAfter.toLongLong(&numeric);
  if(numeric&&seconds>=0)delay=qMax(delay,seconds>60?61000:seconds*1000);
  else if(!retryAfter.isEmpty()){
   auto date=QDateTime::fromString(QString::fromLatin1(retryAfter),Qt::RFC2822Date);
   if(date.isValid())delay=qMax(delay,QDateTime::currentDateTimeUtc().msecsTo(date));
  }
  // Do not retry sooner than requested, or hold a refresh open indefinitely.
  if(delay<=60000){
   feedAttempts.insert(feed.name,attempt+1);
   recordFeedHealth(feed,"retrying",status,QString(),0);
   qInfo()<<"Current: feed RETRY"<<feed.name<<"HTTP"<<status<<"error"<<int(error)<<"attempt"<<attempt+1<<"delay ms"<<delay;
   reply->deleteLater();--activeFeeds;
   QTimer::singleShot(int(delay),this,[this,feed](){queuedFeeds.append(feed);pumpFeeds();});
   pumpFeeds();return;
  }
 }
 QString failure;int accepted=0;
 if(oversize)failure=QStringLiteral("Feed exceeds size limit");
 else if(reply->property("currentTimeout").toBool())failure=QStringLiteral("Feed request timed out");
 else if(reply->error()!=QNetworkReply::NoError)failure=reply->errorString();
 else if(!redirect.isEmpty()||(status>=300&&status<400))failure=QStringLiteral("HTTP redirect rejected or limit reached");
 else if(status<200||status>=300)failure=QStringLiteral("Unexpected HTTP status");
 if(failure.isEmpty()&&db.transaction()){
 bool writesOk=true;
 QXmlStreamReader xml(reply->readAll());
 QString title,url,date,summary,body,author,image;bool item=false;bool rootSeen=false;
 while(!xml.atEnd()){
 xml.readNext();
 if(xml.isStartElement()){
 auto n=xml.name();
 if(!rootSeen){rootSeen=true;if(n!="rss"&&n!="feed"&&n!="RDF"){failure=QStringLiteral("Not RSS or Atom");break;}}
 if(n=="item"||n=="entry"){item=true;title.clear();url.clear();date.clear();summary.clear();body.clear();author.clear();image.clear();}
 else if(item&&image.isEmpty()&&((xml.namespaceUri()=="http://search.yahoo.com/mrss/"&&(n=="thumbnail"||n=="content")&&xml.attributes().value("medium")!="video")||(n=="enclosure"&&xml.attributes().value("type").toString().startsWith("image/")))){
 const auto candidate=QUrl(xml.attributes().value("url").toString());
 if(candidate.isValid()&&candidate.scheme()=="https"&&!candidate.host().isEmpty()&&candidate.userInfo().isEmpty())image=candidate.toString();
 }
 else if(item&&n=="title")title=xml.readElementText(QXmlStreamReader::IncludeChildElements);
 else if(item&&n=="link"){auto href=xml.attributes().value("href");if(href.isEmpty())url=xml.readElementText();else if(xml.attributes().value("rel").isEmpty()||xml.attributes().value("rel")=="alternate")url=href.toString();}
 else if(item&&(n=="description"||n=="summary"))summary=feedText(xml.readElementText(QXmlStreamReader::IncludeChildElements));
 else if(item&&(n=="encoded"||n=="content")){if(xml.namespaceUri()=="http://purl.org/rss/1.0/modules/content/"||xml.namespaceUri()=="http://www.w3.org/2005/Atom")body=feedText(xml.readElementText(QXmlStreamReader::IncludeChildElements));}
 else if(item&&(n=="creator"||n=="author"))author=feedText(xml.readElementText(QXmlStreamReader::IncludeChildElements)).left(300);
 else if(item&&(n=="pubDate"||n=="published"||n=="updated"))date=xml.readElementText();
 }else if(xml.isEndElement()&&(xml.name()=="item"||xml.name()=="entry")){
 item=false;QUrl link(url.trimmed());
 if(!title.trimmed().isEmpty()&&link.isValid()&&!link.host().isEmpty()&&(link.scheme()=="https"||link.scheme()=="http")){
 ++accepted;
 auto time=QDateTime::fromString(date,Qt::RFC2822Date);if(!time.isValid())time=QDateTime::fromString(date,Qt::ISODate);
 QSqlQuery q;q.prepare("INSERT OR IGNORE INTO articles(url,title,source,published) VALUES(?,?,?,?)");q.addBindValue(link.toString());q.addBindValue(title.trimmed());q.addBindValue(feed.name);q.addBindValue(time.isValid()?(time.toMSecsSinceEpoch()/1000):(QDateTime::currentMSecsSinceEpoch()/1000));if(!q.exec())writesOk=false;
 if(!image.isEmpty()){
 QSqlQuery i;i.prepare("INSERT OR REPLACE INTO article_images(url,image) VALUES(?,?)");i.addBindValue(link.toString());i.addBindValue(image);if(!i.exec())writesOk=false;
 }
 if(!summary.isEmpty()||!body.isEmpty()||!author.isEmpty()){
 QSqlQuery c;c.prepare("INSERT OR IGNORE INTO article_content(url,summary,body,author) VALUES(?,'','','')");c.addBindValue(link.toString());if(!c.exec())writesOk=false;
 c.prepare("UPDATE article_content SET summary=CASE WHEN ?<>'' THEN ? ELSE summary END,body=CASE WHEN ?<>'' THEN ? ELSE body END,author=CASE WHEN ?<>'' THEN ? ELSE author END WHERE url=?");
 c.addBindValue(summary);c.addBindValue(summary);c.addBindValue(body);c.addBindValue(body);c.addBindValue(author);c.addBindValue(author);c.addBindValue(link.toString());if(!c.exec())writesOk=false;
 }
 }
 }
 }

 if(xml.hasError())failure=QStringLiteral("Invalid XML: ")+xml.errorString();
 if(!rootSeen&&failure.isEmpty())failure=QStringLiteral("Empty response");
 if(!writesOk&&failure.isEmpty())failure=QStringLiteral("Database write failed");
 if(!failure.isEmpty())db.rollback();
 else if(!db.commit()){db.rollback();failure=QStringLiteral("Database commit failed");}
 }else if(failure.isEmpty())failure=QStringLiteral("Database transaction failed");
 QString healthReason;
 if(oversize)healthReason="oversize";
 else if(reply->property("currentTimeout").toBool())healthReason="timeout";
 else if(status>=300&&status<400)healthReason="redirect";
 else if(status>=400)healthReason="http";
 else if(reply->error()!=QNetworkReply::NoError)healthReason="network";
 else if(!failure.isEmpty())healthReason=failure.contains("Database",Qt::CaseInsensitive)?"database":"xml";
 recordFeedHealth(feed,failure.isEmpty()?"ok":"failed",status,healthReason,accepted);
 if(!failure.isEmpty()){
 message=
//% "Some feeds could not be retrieved"
qtTrId("current-some-feeds-could-not-be-retrieved");
 qWarning()<<"Current: feed FAILED"<<feed.name<<"HTTP"<<status<<"reason"<<failure<<"redirect host"<<redirect.host();
 }else qInfo()<<"Current: feed OK"<<feed.name<<"HTTP"<<status<<"articles"<<accepted<<"processing ms"<<elapsed.elapsed();
 reply->deleteLater();--activeFeeds;finishRefresh();pumpFeeds();
 });
}

void NewsEngine::finishRefresh(){
 if(--pending==0){if(message==
//% "Refreshing"
qtTrId("current-refreshing"))message=
//% "Refresh complete"
qtTrId("current-refresh-complete");qInfo()<<"Current: refresh END"<<message;QSqlQuery q;q.prepare("DELETE FROM articles WHERE saved=0 AND published<?");q.addBindValue((QDateTime::currentMSecsSinceEpoch()/1000)-14*86400);q.exec();q.exec("DELETE FROM opened WHERE url NOT IN (SELECT url FROM articles)");q.exec("DELETE FROM article_content WHERE url NOT IN (SELECT url FROM articles)");q.exec("DELETE FROM publisher_text WHERE url NOT IN (SELECT url FROM articles)");q.exec("DELETE FROM article_images WHERE url NOT IN (SELECT url FROM articles)");
#ifdef CURRENT_WITH_E5
 scheduleSemantic();
#endif
 emit changed();
 emit refreshStateChanged();
 }
}
void NewsEngine::refreshDiscovery(){
 const QString lang=language();
 QSettings().setValue("discovery/lastAttempt",(QDateTime::currentMSecsSinceEpoch()/1000));
 QUrl endpoint("https://api.gdeltproject.org/api/v2/doc/doc");
 QUrlQuery query;
 // Fixed editorial query, independent of reading history and followed topics.
 query.addQueryItem("query",QString("(government OR economy OR science OR technology OR health OR culture) sourcelang:")+(lang=="de"?"german":"english"));
 query.addQueryItem("mode","ArtList");query.addQueryItem("format","json");query.addQueryItem("timespan","24h");query.addQueryItem("maxrecords","100");query.addQueryItem("sort","DateDesc");endpoint.setQuery(query);
 QNetworkRequest request(endpoint);request.setRawHeader("User-Agent","Current/0.1.0 (Sailfish news reader)");
 auto reply=network.get(request);
 QTimer::singleShot(30000,reply,[reply](){if(reply->isRunning())reply->abort();});
 connect(reply,&QNetworkReply::downloadProgress,reply,[reply](qint64 received,qint64){if(received>2*1024*1024)reply->abort();});
 connect(reply,&QNetworkReply::finished,this,[this,reply,lang](){
 QJsonParseError error;auto doc=QJsonDocument::fromJson(reply->readAll(),&error);
 if(reply->error()!=QNetworkReply::NoError||error.error!=QJsonParseError::NoError||!doc.isObject()||!doc.object().value("articles").isArray()){discoveryFailed=true;emit feedHealthChanged();message=
//% "Some news sources could not be retrieved"
qtTrId("current-some-news-sources-could-not-be-retrieved");qWarning()<<"Current: discovery FAILED HTTP"<<reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt()<<"network error"<<int(reply->error())<<"JSON error"<<int(error.error);}
 else qInfo()<<"Current: discovery OK";
 if(reply->error()==QNetworkReply::NoError&&error.error==QJsonParseError::NoError&&doc.isObject()&&doc.object().value("articles").isArray()&&discoveryEnabled()){
 const auto items=doc.object().value("articles").toArray();int count=0;
 for(const auto &value:items){if(++count>100)break;auto item=value.toObject();QUrl url(item.value("url").toString());auto title=item.value("title").toString().trimmed().left(500);
 if(!url.isValid()||url.host().isEmpty()||!url.userInfo().isEmpty()||(url.scheme()!="https"&&url.scheme()!="http")||title.isEmpty())continue;
 auto time=QDateTime::fromString(item.value("seendate").toString(),"yyyyMMdd'T'HHmmss'Z'");time.setTimeSpec(Qt::UTC);if(!time.isValid())continue;
 auto domain=url.host().toLower();if(domain.startsWith("www."))domain=domain.mid(4);
 QSqlQuery q;q.prepare("INSERT OR IGNORE INTO articles(url,title,source,published) VALUES(?,?,?,?)");q.addBindValue(url.toString());q.addBindValue(title);q.addBindValue("GDELT:"+lang+":"+domain);q.addBindValue((time.toMSecsSinceEpoch()/1000));q.exec();
 }
 }
 reply->deleteLater();finishRefresh();
 });
}

#ifdef CURRENT_WITH_E5
void NewsEngine::startSemantic(const QString &path){
 // Explicit developer opt-in, never enabled by the ordinary RPM.
 const bool development=!qgetenv("CURRENT_DEV_ROOT").isEmpty();
 if(development&&qgetenv("CURRENT_EXPERIMENTAL_E5")!="1")return;
 semanticEnabled=true;
 semanticModel=QString::fromLocal8Bit(qgetenv("CURRENT_E5_MODEL"));
 semanticTokenizer=QString::fromLocal8Bit(qgetenv("CURRENT_E5_TOKENIZER"));
 semanticRevision=QString::fromLocal8Bit(qgetenv("CURRENT_E5_REVISION"));
 if(!development){semanticModel=path+"/models/model.onnx";semanticTokenizer=path+"/models/sentencepiece.bpe.model";semanticRevision="761b726dd34fb83930e26aab4e9ac3899aa1fa78";}
 semanticCachePath=path+"/embeddings.sqlite";
 semanticIdle.setSingleShot(true);semanticIdle.setInterval(60000);
 connect(&semanticIdle,&QTimer::timeout,this,[this](){
  if(semanticWorker.isIdle()){
   if(semanticWorker.stop())qInfo()<<"Current: semantic helper idle shutdown";
   else {semanticBroken=true;semanticReady=false;vectors.clear();emit changed();}
  }
 });
 connect(qGuiApp,&QGuiApplication::applicationStateChanged,this,[this](Qt::ApplicationState state){
  if(state==Qt::ApplicationActive)scheduleSemantic();
 });
 semanticTimer.setSingleShot(true);semanticTimer.setInterval(800);
 connect(&semanticTimer,&QTimer::timeout,this,[this](){if(mode=="personal"||mode=="headlines"||mode=="local")emit changed();scheduleSemantic();});
 connect(&semanticWorker,&EmbeddingWorker::initialized,this,[this](bool ok,const QString &error){semanticReady=ok;if(ok){qInfo()<<"Current: semantic engine ready";semanticIdle.start();scheduleSemantic();}else {semanticBroken=true;semanticIdle.stop();vectors.clear();qWarning()<<"Current: semantic engine unavailable; keyword fallback"<<error;emit changed();}});
 connect(&semanticWorker,&EmbeddingWorker::completed,this,[this](const QString &title,const QByteArray &bytes,const QString &){
  inFlight.remove(title);
  if(bytes.size()==384*4){QDataStream stream(bytes);stream.setByteOrder(QDataStream::LittleEndian);stream.setFloatingPointPrecision(QDataStream::SinglePrecision);Semantic::Vector v(384);for(float &x:v)stream>>x;if(stream.status()==QDataStream::Ok&&Semantic::normalize(v))vectors.insert(title,v);else failed.insert(title);}else failed.insert(title);
  if(inFlight.isEmpty())semanticIdle.start();
  if(!semanticTimer.isActive())semanticTimer.start();
 });
 if(!development){
  modelManagerObject=new ModelManager(path,this);
  connect(modelManagerObject,&ModelManager::modelReady,this,[this](){
   semanticBroken=false;semanticReady=false;failed.clear();inFlight.clear();vectors.clear();
   emit changed();scheduleSemantic();
  });
 }
 qInfo()<<"Current: semantic helper configured (lazy startup)";
}
void NewsEngine::scheduleSemantic(){
 if(!semanticEnabled||semanticBroken||pending>0||qGuiApp->applicationState()!=Qt::ApplicationActive)return;
 if(modelManagerObject&&!modelManagerObject->ready())return;
 const bool recommendations=mode=="personal"&&neuralRecommendations();
 const bool coverage=(mode=="personal"||mode=="headlines"||mode=="local")&&neuralCoverage();
 if(!recommendations&&!coverage)return;
 QStringList wanted;QSet<QString> seen;
 auto collect=[&](QSqlQuery &q){while(q.next()){auto t=q.value(0).toString();if(!seen.contains(t)){wanted.append(t);seen.insert(t);}}};
 if(recommendations){QSqlQuery history("SELECT title FROM semantic_events WHERE ABS(weight)>=0.1 ORDER BY updated DESC LIMIT 200");collect(history);}
 if(!coverage&&wanted.isEmpty())return;
 // Coverage is useful before any personal feedback. Only recent enabled sources
 // participate in the bounded candidate set; feedback remains separate.
 const auto disabled=QSettings().value("disabledSources").toStringList();
 const auto enabled=QSettings().value("enabledOptionalSources").toStringList();
 const auto selectedRegion=region(),selectedCountry=editionCountry();
 const auto languages=preferredLanguages();const bool restrict=restrictLanguages();
 QSet<QString> allowed;
 for(const auto &source:allSources())if(sourceActive(source,selectedRegion,selectedCountry,languages,restrict,disabled,enabled)&&(mode!="local"||localSource(source,selectedCountry,selectedRegion)))allowed.insert(source.name);
 QSqlQuery candidates;candidates.prepare("SELECT title,source FROM articles WHERE published>=? ORDER BY published DESC,url");
 candidates.addBindValue(QDateTime::currentMSecsSinceEpoch()/1000-48*3600);
 if(candidates.exec()){
  int count=0;
  while(count<600&&candidates.next()){
   if(!allowed.contains(candidates.value(1).toString())&&(mode=="local"||!discoverySource(candidates.value(1).toString(),language(),discoveryEnabled()&&(!restrict||languages.contains(language())))))continue;
   auto title=candidates.value(0).toString();
   if(!seen.contains(title)){wanted.append(title);seen.insert(title);++count;}
  }
 }
 for(auto it=vectors.begin();it!=vectors.end();)if(!seen.contains(it.key()))it=vectors.erase(it);else ++it;
 for(auto it=failed.begin();it!=failed.end();)if(!seen.contains(*it))it=failed.erase(it);else ++it;
 for(const auto &title:wanted){if(title.isEmpty()||title.toUtf8().size()>16384||vectors.contains(title)||inFlight.contains(title)||failed.contains(title))continue;if(inFlight.size()>=16)break;
  if(!semanticWorker.isRunning()){
   if(!semanticWorker.start(semanticModel,semanticTokenizer,semanticRevision,semanticCachePath)){semanticBroken=true;semanticReady=false;vectors.clear();qWarning()<<"Current: semantic configuration incomplete; keyword fallback";emit changed();}
   return;
  }
  if(!semanticWorker.isReady())return;
  if(semanticWorker.request(title,title)){semanticIdle.stop();inFlight.insert(title);}}
}
void NewsEngine::applyNeuralPreferences(){
 semanticIdle.stop();semanticTimer.stop();
 bool stopped=semanticWorker.stop();
 inFlight.clear();failed.clear();
 if(!stopped){semanticBroken=true;semanticReady=false;vectors.clear();return;}
 if(!neuralRecommendations()&&!neuralCoverage()){semanticReady=false;vectors.clear();return;}
 // Retain previously computed vectors when switching between enabled features.
 scheduleSemantic();
}
void NewsEngine::resetSemantic(){
 semanticIdle.stop();semanticTimer.stop();
 bool stopped=semanticWorker.stop();
 semanticReady=false;vectors.clear();inFlight.clear();failed.clear();
 const auto cachePath=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)+"/embeddings.sqlite";
 bool removed=stopped;
 if(stopped)for(const auto &suffix:QStringList{"","-wal","-shm","-journal"}){
  const auto file=cachePath+suffix;
  if(QFile::exists(file)&&!QFile::remove(file))removed=false;
 }
 semanticBroken=!removed;
 if(removed)qInfo()<<"Current: semantic cache reset";
 else qWarning()<<"Current: semantic cache reset incomplete; keyword fallback";
}
std::vector<Semantic::Example> NewsEngine::semanticHistory() const{
 std::vector<Semantic::Example> result;const auto now=(QDateTime::currentMSecsSinceEpoch()/1000);
 QSqlQuery q("SELECT title,weight,updated FROM semantic_events ORDER BY updated DESC LIMIT 200");
 while(q.next()){auto it=vectors.constFind(q.value(0).toString());if(it==vectors.constEnd())continue;double w=Ranking::decay(q.value(1).toDouble(),(now-q.value(2).toLongLong())/86400.0);if(std::abs(w)>=0.1)result.push_back({it.value(),w});}return result;
}
#endif
