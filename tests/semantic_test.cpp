#include "../src/semantic.h"
#include <cassert>
#include <limits>
int main(){
 using namespace Semantic;
 Vector a={1,0},b={0,1},c={0.8f,0.6f};
 assert(cosine(a,a)>0.999);
 assert(cosine(a,b)==0);
 assert(cosine(a,Vector{1})==0);
 assert(cosine(a,Vector{std::numeric_limits<float>::quiet_NaN(),0})==0);
 assert(relevance(a,{{a,6}})>0.99);
 assert(relevance(a,{{a,-6}})<-0.99);
 assert(relevance(b,{{a,6}})==0);
 assert(relevance(c,{{a,6}})>0);
 assert(relevance(a,{{a,6},{a,-6}})==0);
 Vector z={0,0};assert(!normalize(z));
 Vector n={3,4};assert(normalize(n));assert(std::abs(n[0]-0.6)<1e-6);
}
