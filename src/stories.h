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
inline bool discoverySlot(int index) {return index%7==6;}
}
