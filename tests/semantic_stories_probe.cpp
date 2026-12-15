#include "../src/stories.h"
#include <iostream>
#include <cstdlib>
#include <limits>
using Words=std::set<std::string>;
static void check(bool ok,const char *label){if(!ok){std::cerr<<"FAIL: "<<label<<std::endl;std::exit(1);}std::cout<<"PASS: "<<label<<std::endl;}
int main(){
 Words a{"bishop","leeds","appointed","diocese"},b{"bishop","leeds","appointment","announced"},empty;
 check(!Stories::sameEvent(a,b,2),"lexical baseline remains unchanged");
 check(Stories::semanticCandidate(a,b,empty,empty,2,true)&&Stories::semanticMatch(.86),"guarded semantic extension");
 check(!Stories::semanticMatch(.849),"below threshold rejected");
 check(!Stories::semanticCandidate(a,b,empty,empty,25,true),"outside semantic time window");
 check(!Stories::semanticCandidate(a,b,empty,empty,2,false),"same publisher extension rejected");
 check(!Stories::semanticCandidate(a,b,Words{"2026"},Words{"2027"},2,true),"conflicting numbers rejected");
 check(Stories::semanticCandidate(a,b,Words{"2026"},Words{"2026"},2,true),"matching numbers accepted");
 check(!Stories::semanticCandidate(a,Words{"bishop","roof","restoration"},empty,empty,2,true),"weak lexical overlap rejected");
 check(!Stories::semanticCandidate(a,Words{"kirche","bischof"},empty,empty,2,true),"no shared anchors rejected");
 check(!Stories::semanticMatch(std::numeric_limits<double>::quiet_NaN()),"invalid score rejected");
 check(Stories::sameEvent(a,a,47),"existing lexical grouping preserved");
 check(!Stories::sameEvent(a,a,49),"existing lexical time limit preserved");
 std::cout<<"PASS: guarded semantic story grouping fixture"<<std::endl;
}
