#pragma once
#include <QObject>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include <QNetworkAccessManager>
#include <QSqlDatabase>
#include <QSet>
#include <QHash>
#include <QUrl>
#include "sources.h"
#ifdef CURRENT_WITH_E5
#include "embeddingworker.h"
#include "modelmanager.h"
#include "semantic.h"
#include <QHash>
#include <QSet>
#include <QTimer>
#endif
class NewsEngine : public QObject {
 Q_OBJECT
 Q_PROPERTY(QVariantList articles READ articles NOTIFY changed)
 Q_PROPERTY(QVariantList interests READ interests NOTIFY changed)
 Q_PROPERTY(QVariantList sources READ sources NOTIFY changed)
 Q_PROPERTY(QVariantList feedHealth READ feedHealth NOTIFY feedHealthChanged)
 Q_PROPERTY(QString refreshSummary READ refreshSummary NOTIFY feedHealthChanged)
 Q_PROPERTY(QString region READ region NOTIFY changed)
 Q_PROPERTY(QString language READ language NOTIFY changed)
 Q_PROPERTY(QString editionCountry READ editionCountry NOTIFY changed)
 Q_PROPERTY(QStringList preferredLanguages READ preferredLanguages NOTIFY changed)
 Q_PROPERTY(bool restrictLanguages READ restrictLanguages NOTIFY changed)
 Q_PROPERTY(QStringList topics READ topics NOTIFY changed)
 Q_PROPERTY(QStringList followedSources READ followedSources NOTIFY changed)
 Q_PROPERTY(bool discoveryEnabled READ discoveryEnabled NOTIFY changed)
 Q_PROPERTY(bool imagesEnabled READ imagesEnabled NOTIFY imagePreferenceChanged)
 Q_PROPERTY(bool autoLoadArticles READ autoLoadArticles NOTIFY readingPreferencesChanged)
 Q_PROPERTY(int readingSize READ readingSize NOTIFY readingPreferencesChanged)
 Q_PROPERTY(bool hideRead READ hideRead NOTIFY changed)
 Q_PROPERTY(bool busy READ busy NOTIFY refreshStateChanged)
 Q_PROPERTY(QString status READ status NOTIFY refreshStateChanged)
 Q_PROPERTY(bool neuralAvailable READ neuralAvailable CONSTANT)
 Q_PROPERTY(QObject* modelManager READ modelManager CONSTANT)
 Q_PROPERTY(bool neuralRecommendations READ neuralRecommendations NOTIFY changed)
 Q_PROPERTY(bool neuralCoverage READ neuralCoverage NOTIFY changed)
 Q_PROPERTY(QString neuralStatus READ neuralStatus NOTIFY changed)
 Q_PROPERTY(QString applicationVersion READ applicationVersion CONSTANT)
public:
 bool neuralAvailable() const;
 QObject *modelManager() const;
 Q_INVOKABLE void removeNeuralModel();
 bool neuralRecommendations() const;
 bool neuralCoverage() const;
 QString neuralStatus() const;
 QString applicationVersion() const;
 Q_INVOKABLE void setNeuralRecommendations(bool enabled);
 Q_INVOKABLE void setNeuralCoverage(bool enabled);
 Q_INVOKABLE void clearNeuralCache();
 explicit NewsEngine(QObject *parent=nullptr);
 QVariantList articles() const;
 QVariantList interests() const;
 QStringList topics() const;
 QStringList followedSources() const;
 Q_INVOKABLE void followTopic(const QString &topic);
 Q_INVOKABLE void unfollowTopic(const QString &topic);
 Q_INVOKABLE void followSource(const QString &source,bool enabled);
 Q_INVOKABLE QVariantList search(const QString &query) const;
 QVariantList sources() const;
 QVariantList feedHealth() const;
 QString refreshSummary() const;
 Q_INVOKABLE void addCustomSource(const QString &url,const QString &name,const QString &country,const QString &category,const QString &language);
 Q_INVOKABLE QString exportOpml() const;
 Q_INVOKABLE QVariantMap previewOpml(const QString &xml) const;
 Q_INVOKABLE int importOpml(const QString &xml);
 Q_INVOKABLE void editCustomSource(const QString &oldName,const QString &url,const QString &name,const QString &country,const QString &category,const QString &language);
 Q_INVOKABLE void removeCustomSource(const QString &name);
 Q_INVOKABLE void updateCustomSource(const QString &name,const QString &country,const QString &category,const QString &language);
 Q_PROPERTY(bool validatingSource READ validatingSource NOTIFY customValidationChanged)
 bool validatingSource() const {return customValidating;}
 Q_PROPERTY(QString customSourceStatus READ customSourceStatus NOTIFY customValidationChanged)
 QString customSourceStatus() const {return customStatus;}
 QString region() const;
 QString language() const;
 QString editionCountry() const;
 QStringList preferredLanguages() const;
 bool restrictLanguages() const;
 Q_INVOKABLE void setEditionCountry(const QString &value);
 Q_INVOKABLE void setPreferredLanguage(const QString &value,bool enabled);
 Q_INVOKABLE void setRestrictLanguages(bool enabled);
 Q_INVOKABLE void setRegion(const QString &value);
 Q_INVOKABLE void setLanguage(const QString &value);
 Q_INVOKABLE void setSourceEnabled(const QString &name,bool enabled);
 Q_INVOKABLE void removeInterest(const QString &word);
 bool discoveryEnabled() const;
 Q_INVOKABLE void setDiscoveryEnabled(bool enabled);
 bool busy() const { return pending>0; }
 QString status() const { return message; }
 Q_INVOKABLE void refresh();
 Q_INVOKABLE void startupRefresh();
 Q_INVOKABLE void refreshPublication(const QString &name);
 Q_INVOKABLE QVariantList publicationArticles(const QString &name) const;
 Q_INVOKABLE bool hasPublication(const QString &name) const;
 Q_INVOKABLE void selectMode(const QString &mode);
 Q_INVOKABLE void feedback(const QString &url,int weight);
 Q_INVOKABLE QVariantMap articleDetails(const QString &url) const;
 bool autoLoadArticles() const;
 int readingSize() const;
 bool hideRead() const;
 Q_INVOKABLE void setAutoLoadArticles(bool enabled);
 Q_INVOKABLE void setReadingSize(int size);
 Q_INVOKABLE void setHideRead(bool enabled);
 Q_INVOKABLE void fetchArticle(const QString &url);
 bool imagesEnabled() const;
 Q_INVOKABLE void setImagesEnabled(bool enabled);
 Q_INVOKABLE QUrl cachedImage(const QString &article) const;
 Q_INVOKABLE void clearImageCache();
 Q_INVOKABLE void requestImage(const QString &article);
 Q_INVOKABLE void save(const QString &url);
 Q_INVOKABLE void resetLearning();
signals:
 void changed();
 void customValidationChanged();
 void refreshStateChanged();
 void feedHealthChanged();
 void readingPreferencesChanged();
 void imagePreferenceChanged();
 void imageAvailable(const QString &article);
 void imageRequestFinished();
 void articleFetchFinished(const QString &url,bool ok);
private:
 QList<NewsSource> allSources() const;
 void validateCustomSource(const QString &oldName,const QString &raw,const QString &label,const QString &country,const QString &category,const QString &language);
 void validateCustomHop(const QString &oldName,const QUrl &origin,const QUrl &url,const QString &label,const QString &country,const QString &category,const QString &language,int hops,QSet<QUrl> visited);
 bool customValidating=false;
 QString customStatus;
 QNetworkAccessManager customNetwork;
 mutable bool articleCacheValid=false;
 mutable QVariantList articleCache;
 QVariantList buildArticles() const;
 QSqlDatabase db;
 QNetworkAccessManager network;
 QNetworkAccessManager readerNetwork;
 QNetworkAccessManager imageNetwork;
 QSet<QString> imagePending,imageAttempted;
 QString imagePath(const QString &article) const;
 void trimImages();
 QSet<QString> readerPending;
 void fetchArticleHop(const QString &key,const QUrl &target,int redirects);
 QList<NewsSource> queuedFeeds;
 QHash<QString,int> feedAttempts;
 QHash<QString,QString> liveFeedStates;
 int feedSuccesses=0,feedFailures=0,feedTotal=0;
 bool discoveryAttempted=false,discoveryFailed=false;
 void recordFeedHealth(const NewsSource &feed,const QString &state,int http,const QString &reason,int articles);
 bool refreshStarted=false;
 void beginRefresh(bool startup,const QString &publication=QString());
 int activeFeeds=0;
 void pumpFeeds();
 void fetchFeedHop(const NewsSource &feed,const QUrl &target,int hops,QSet<QUrl> visited);
 void refreshDiscovery();
 void finishRefresh();
#ifdef CURRENT_WITH_E5
 ModelManager *modelManagerObject=nullptr;
 EmbeddingWorker semanticWorker;
 QHash<QString,Semantic::Vector> vectors;
 QSet<QString> inFlight,failed;
 QTimer semanticTimer,semanticIdle;
 bool semanticReady=false,semanticEnabled=false,semanticBroken=false;
 QString semanticModel,semanticTokenizer,semanticRevision,semanticCachePath;
 void resetSemantic();
 void applyNeuralPreferences();
 void startSemantic(const QString &path);
 void scheduleSemantic();
 std::vector<Semantic::Example> semanticHistory() const;
#endif
 int pending=0;
 QString mode="personal",message;
};
