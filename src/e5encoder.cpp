#include "e5encoder.h"
#include <cstdint>
#include <stdexcept>
#include <algorithm>
#ifdef CURRENT_WITH_E5
#include <onnxruntime_cxx_api.h>
#include <sentencepiece_processor.h>
struct E5Encoder::Impl {
 Ort::Env env{ORT_LOGGING_LEVEL_WARNING,"current"};
 std::unique_ptr<Ort::Session> session;
 sentencepiece::SentencePieceProcessor tokenizer;
};
#else
struct E5Encoder::Impl {};
#endif
E5Encoder::E5Encoder():impl(new Impl){}
E5Encoder::~E5Encoder()=default;
bool E5Encoder::ready() const {
#ifdef CURRENT_WITH_E5
 return bool(impl->session);
#else
 return false;
#endif
}
bool E5Encoder::load(const std::string &model,const std::string &tokenizer,std::string &error){
#ifdef CURRENT_WITH_E5
 impl->session.reset();
 try {
  auto status=impl->tokenizer.Load(tokenizer);
  if(!status.ok())throw std::runtime_error(status.ToString());
  if(impl->tokenizer.unk_id()!=0||impl->tokenizer.bos_id()!=1||impl->tokenizer.eos_id()!=2)
   throw std::runtime_error("Unexpected SentencePiece special tokens");
  Ort::SessionOptions options;
  options.SetIntraOpNumThreads(2);
  options.SetInterOpNumThreads(1);
  options.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_EXTENDED);
  auto session=std::unique_ptr<Ort::Session>(new Ort::Session(impl->env,model.c_str(),options));
  Ort::AllocatorWithDefaultOptions allocator;
  if(session->GetInputCount()!=2)throw std::runtime_error("Expected two model inputs");
  bool ids=false,mask=false,output=false;
  for(size_t i=0;i<session->GetInputCount();++i){
   auto n=session->GetInputNameAllocated(i,allocator);
   const std::string name(n.get());
   ids|=name=="input_ids";mask|=name=="attention_mask";
   auto info=session->GetInputTypeInfo(i).GetTensorTypeAndShapeInfo();
   if(info.GetElementType()!=ONNX_TENSOR_ELEMENT_DATA_TYPE_INT64||info.GetShape().size()!=2)
    throw std::runtime_error("Unexpected model input type");
  }
  for(size_t i=0;i<session->GetOutputCount();++i){
   auto n=session->GetOutputNameAllocated(i,allocator);
   if(std::string(n.get())=="last_hidden_state")output=true;
  }
  if(!ids||!mask||!output)throw std::runtime_error("Unsupported E5 graph");
  impl->session=std::move(session);error.clear();return true;
 }catch(const std::exception &e){error=e.what();return false;}
#else
 (void)model;(void)tokenizer;error="Neural backend not compiled";return false;
#endif
}
Semantic::Vector E5Encoder::encode(const std::string &headline,std::string &error){
#ifdef CURRENT_WITH_E5
 try{
  if(!ready())throw std::runtime_error("Model unavailable");
  if(headline.empty()||headline.size()>16384)throw std::runtime_error("Invalid headline");
  std::vector<int> pieces;
  auto status=impl->tokenizer.Encode("query: "+headline,&pieces);
  if(!status.ok())throw std::runtime_error(status.ToString());
  // XLM-R fairseq mapping: BOS=0, PAD=1, EOS=2, UNK=3.
  // Regular SentencePiece ids are shifted by one.
  std::vector<int64_t> ids{0};
  for(int p:pieces){if(ids.size()>=511)break;ids.push_back(p==0?3:int64_t(p)+1);}
  ids.push_back(2);
  std::vector<int64_t> mask(ids.size(),1);
  int64_t shape[]={1,int64_t(ids.size())};
  auto memory=Ort::MemoryInfo::CreateCpu(OrtArenaAllocator,OrtMemTypeDefault);
  Ort::Value tensors[]={
   Ort::Value::CreateTensor<int64_t>(memory,ids.data(),ids.size(),shape,2),
   Ort::Value::CreateTensor<int64_t>(memory,mask.data(),mask.size(),shape,2)
  };
  const char *inputs[]={"input_ids","attention_mask"};
  const char *outputs[]={"last_hidden_state"};
  auto result=impl->session->Run(Ort::RunOptions{nullptr},inputs,tensors,2,outputs,1);
  auto info=result.at(0).GetTensorTypeAndShapeInfo();
  auto dims=info.GetShape();
  if(info.GetElementType()!=ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT||dims.size()!=3||dims[0]!=1||dims[1]!=shape[1]||dims[2]!=384)
   throw std::runtime_error("Unexpected E5 output shape");
  auto data=result.at(0).GetTensorData<float>();
  Semantic::Vector v(384,0);
  for(size_t i=0;i<ids.size();++i)for(size_t j=0;j<v.size();++j)v[j]+=data[i*384+j]/ids.size();
  if(!Semantic::normalize(v))throw std::runtime_error("Invalid embedding");
  error.clear();return v;
 }catch(const std::exception &e){error=e.what();return {};}
#else
 (void)headline;error="Neural backend not compiled";return {};
#endif
}
