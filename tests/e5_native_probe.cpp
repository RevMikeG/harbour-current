#include "../src/e5encoder.h"
#include <chrono>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <sys/resource.h>
int main(int argc,char **argv){
 if(argc!=3){std::cerr<<"Usage: e5-native model.onnx tokenizer.model\n";return 2;}
 using Clock=std::chrono::steady_clock;
 auto start=Clock::now();
 std::cerr<<"Loading E5 session"<<std::endl;
 E5Encoder encoder;std::string error;
 if(!encoder.load(argv[1],argv[2],error)){std::cerr<<"FAIL: load: "<<error<<std::endl;return 1;}
 std::cout<<"Load ms: "<<std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now()-start).count()<<std::endl;
 const char *texts[]={
 "The diocese appoints a new bishop",
 "Die Diözese ernennt einen neuen Bischof",
 "Hiippakunta nimittää uuden piispan",
 "Electric car battery charging technology",
 "The diocese appoints a new bishop"};
 std::vector<Semantic::Vector> vectors;
 for(const auto *text:texts){
  start=Clock::now();auto v=encoder.encode(text,error);
  if(v.size()!=384){std::cerr<<"FAIL: embedding: "<<error<<std::endl;return 1;}
  double norm=0;for(float x:v){if(!std::isfinite(x))return 1;norm+=double(x)*x;}
  if(std::abs(norm-1)>0.001){std::cerr<<"FAIL: normalization"<<std::endl;return 1;}
  std::cout<<"PASS: 384 finite normalized values; ms="<<std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now()-start).count()<<" | "<<text<<std::endl;
  vectors.push_back(v);
 }
 double de=Semantic::cosine(vectors[0],vectors[1]),fi=Semantic::cosine(vectors[0],vectors[2]),other=Semantic::cosine(vectors[0],vectors[3]),repeat=Semantic::cosine(vectors[0],vectors[4]);
 std::cout<<std::fixed<<std::setprecision(6)<<"EN/DE: "<<de<<"\nEN/FI: "<<fi<<"\nEN/unrelated: "<<other<<"\nRepeat: "<<repeat<<std::endl;
 struct rusage usage{};if(getrusage(RUSAGE_SELF,&usage)==0)std::cout<<"Peak RSS KiB: "<<usage.ru_maxrss<<std::endl;
 if(de<=other||fi<=other||repeat<0.999){std::cerr<<"FAIL: semantic smoke test"<<std::endl;return 1;}
 std::cout<<"PASS: native multilingual inference smoke test"<<std::endl;
}
