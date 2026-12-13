#include "../src/stories.h"
#include <cassert>
#include <set>
#include <string>
int main(){
 using S=std::set<std::string>;
 S a={"battery","factory","opens","yorkshire"};
 S b={"battery","factory","opens","today"};
 assert(Stories::sameEvent(a,b,12));
 assert(!Stories::sameEvent(a,b,49));
 assert(!Stories::sameEvent(a,S{"battery","technology","charging","cars"},1));
 assert(!Stories::sameEvent(S{"battery","factory"},S{"battery","factory"},1));
 assert(Stories::discoverySlot(6));
 assert(!Stories::discoverySlot(5));
}
