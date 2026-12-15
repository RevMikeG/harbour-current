#pragma once
#include "semantic.h"
#include <QSqlDatabase>
#include <QString>
class EmbeddingCache {
public:
 explicit EmbeddingCache(const QString &path);
 ~EmbeddingCache();
 EmbeddingCache(const EmbeddingCache&)=delete;
 EmbeddingCache& operator=(const EmbeddingCache&)=delete;
 bool ready() const;
 Semantic::Vector get(const QString &revision,const QString &headline);
 bool put(const QString &revision,const QString &headline,const Semantic::Vector &vector);
 bool prune(int limit=5000);
 bool clear();
 int count() const;
 static QString identity(const QString &model,const QString &tokenizer,const QString &revision);
private:
 QString connection;
 QSqlDatabase db;
};
