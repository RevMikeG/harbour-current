#include "../src/semantic.h"
#include "../src/ranking.h"
#include <iostream>
#include <cstdlib>
static void check(bool ok,const char *label){if(!ok){std::cerr<<"FAIL: "<<label<<std::endl;std::exit(1);}std::cout<<"PASS: "<<label<<std::endl;}
static Semantic::Vector at(double s){return {float(s),float(std::sqrt(1-s*s))};}
int main(){
 Semantic::Vector base{1,0};
 check(Semantic::relevance(base,{})==0,"no history fallback");
 check(Semantic::relevance(at(.76),{{base,6}})==0,"unrelated no boost");
 check(std::abs(Semantic::relevance(at(.85),{{base,6}})-.25)<1e-5,"bounded topical contribution");
 check(Semantic::relevance(base,{{base,6}})==1,"explicit positive");
 check(Semantic::relevance(base,{{base,-6}})==-1,"explicit negative");
 check(std::abs(Semantic::relevance(base,{{base,1}})-1.0/6)<1e-5,"implicit read weaker");
 check(Semantic::relevance(base,{{base,6},{base,-6}})==0,"conflicting evidence cancels");
 check(Semantic::relevance(base,{{base,20},{base,20}})==1,"no unbounded accumulation");
 check(Semantic::relevance(base,{{base,Ranking::decay(6,30)}})==.5,"feedback decays");
 check(Semantic::relevance(base,{{{1},6}})==0,"invalid dimension ignored");
 std::cout<<"PASS: semantic ranking fixture"<<std::endl;
}
