#pragma once
#include <cmath>
#include <algorithm>
namespace Ranking {
inline double decay(double weight,double days) { return weight*std::pow(0.5,std::max(0.0,days)/30.0); }
inline double update(double weight,int delta) { return std::max(-20.0,std::min(20.0,weight+delta)); }
inline double score(double total,int terms,double hours,bool opened) {
 return total/std::max(1,terms) + 2.0*std::exp(-std::max(0.0,hours)/36.0) - (opened?3.0:0.0);
}
}
