#include "../src/ranking.h"
#include <cassert>
#include <cmath>
int main(){
 using namespace Ranking;
 assert(decay(8,30)==4);
 assert(decay(-8,30)==-4);
 assert(decay(8,-1)==8);
 assert(update(19,6)==20);
 assert(update(-19,-6)==-20);
 assert(score(6,3,4,false)>score(0,3,4,false));
 assert(score(-6,3,4,false)<score(0,3,4,false));
 assert(score(0,3,1,false)>score(0,3,24,false));
 assert(score(0,3,1,true)<score(0,3,1,false));
 assert(std::isfinite(score(0,0,0,false)));
}
