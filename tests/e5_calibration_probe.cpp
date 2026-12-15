#include "../src/e5encoder.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
int main(int argc,char **argv){
 if(argc!=4)return 2;
 E5Encoder encoder;std::string error;
 if(!encoder.load(argv[1],argv[2],error)){std::cerr<<error<<std::endl;return 1;}
 std::ifstream input(argv[3]);if(!input)return 1;
 std::string line;int count=0;
 while(std::getline(input,line)){
  auto pos=line.rfind('\t');if(pos==std::string::npos)return 1;
  auto headline=line.substr(pos+1);auto ids=encoder.tokenIds(headline,error);auto v=encoder.encode(headline,error);
  if(ids.empty()||v.size()!=384){std::cerr<<"FAIL: "<<error<<std::endl;return 1;}
  std::cout<<"ROW\t"<<count++<<"\t";
  for(size_t i=0;i<ids.size();++i)std::cout<<(i?",":"")<<ids[i];
  std::cout<<"\t"<<std::setprecision(9);
  for(size_t i=0;i<v.size();++i)std::cout<<(i?",":"")<<v[i];
  std::cout<<std::endl;
 }
 return count==60?0:1;
}
