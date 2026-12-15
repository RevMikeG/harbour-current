#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
namespace Semantic {
using Vector=std::vector<float>;
inline bool normalize(Vector &v){
 double sum=0;for(float x:v){if(!std::isfinite(x))return false;sum+=double(x)*x;}
 if(sum<1e-12)return false;
 for(float &x:v)x=float(x/std::sqrt(sum));
 return true;
}
inline double cosine(const Vector &a,const Vector &b){
 if(a.empty()||a.size()!=b.size())return 0;
 double ab=0,aa=0,bb=0;
 for(size_t i=0;i<a.size();++i){if(!std::isfinite(a[i])||!std::isfinite(b[i]))return 0;ab+=double(a[i])*b[i];aa+=double(a[i])*a[i];bb+=double(b[i])*b[i];}
 if(aa<1e-12||bb<1e-12)return 0;
 return std::max(-1.0,std::min(1.0,ab/std::sqrt(aa*bb)));
}
struct Example {Vector embedding;double weight;};
// Exploratory topical relevance floor; not a same-event classifier.
constexpr double relevanceFloor=0.80;
constexpr double maxRankingContribution=1.0;
inline double relevance(const Vector &article,const std::vector<Example> &history){
 double positive=0,negative=0;
 for(const auto &e:history){
 if(!std::isfinite(e.weight)||e.embedding.size()!=article.size())continue;
 double similarity=std::max(0.0,(cosine(article,e.embedding)-relevanceFloor)/(1.0-relevanceFloor));
 double strength=std::min(1.0,std::abs(e.weight)/6.0);
 if(e.weight>0)positive=std::max(positive,similarity*strength);
 if(e.weight<0)negative=std::max(negative,similarity*strength);
 }
 return std::max(-1.0,std::min(1.0,positive-negative));
}
}
