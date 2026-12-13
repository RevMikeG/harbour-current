#include "../src/e5encoder.h"
#include <iostream>
int main(int argc,char **argv){
 if(argc!=3){std::cerr<<"Usage: e5-smoke MODEL TOKENIZER\n";return 2;}
 E5Encoder encoder;std::string error;
 if(!encoder.load(argv[1],argv[2],error)){std::cerr<<error<<"\n";return 1;}
 auto a=encoder.encode("Electric vehicle battery technology",error);
 auto b=encoder.encode("Neue Batterien für Elektroautos",error);
 auto c=encoder.encode("Cricket team wins championship",error);
 if(a.size()!=384||b.size()!=384||c.size()!=384){std::cerr<<"Embedding failed: "<<error<<"\n";return 1;}
 double related=Semantic::cosine(a,b),unrelated=Semantic::cosine(a,c);
 std::cout<<"Cross-language similarity: "<<related<<"\nUnrelated similarity: "<<unrelated<<"\n";
 return related>unrelated?0:1;
}
