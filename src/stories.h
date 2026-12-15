#pragma once
#include <algorithm>
#include <cmath>
#include <set>
#include <string>
namespace Stories {
template<class Set> bool sameEvent(const Set &a,const Set &b,double hours) {
 if(std::abs(hours)>48 || a.size()<3 || b.size()<3)return false;
 int shared=0;for(const auto &w:a)if(b.find(w)!=b.end())++shared;
 return shared>=3 && double(shared)/(a.size()+b.size()-shared)>=0.55;
}
// Conservative experimental event matching: semantics alone never merges stories.
template<class Set> bool semanticCandidate(const Set &a,const Set &b,const Set &numbersA,const Set &numbersB,double hours,bool differentPublisher){
 if(!differentPublisher||!std::isfinite(hours)||std::abs(hours)>24)return false;
 if(!numbersA.empty()&&!numbersB.empty()&&numbersA!=numbersB)return false;
 int shared=0;for(const auto &w:a)if(b.find(w)!=b.end())++shared;
 return shared>=2 && double(shared)/(a.size()+b.size()-shared)>=0.20;
}
inline bool semanticMatch(double similarity){return std::isfinite(similarity)&&similarity>=0.85;}
inline bool discoverySlot(int index) {return index%7==6;}
}
