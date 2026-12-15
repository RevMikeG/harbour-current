#include <onnxruntime_cxx_api.h>
#include <sentencepiece_processor.h>
#include <iostream>
#include <string>
int main(int argc,char **argv) {
    const std::string mode=argc>1?argv[1]:"all";
    std::cerr << "ENTER main: " << mode << std::endl;
    if(mode=="all"||mode=="sp"){
        std::cerr << "Constructing SentencePiece" << std::endl;
        sentencepiece::SentencePieceProcessor tokenizer;
        std::cerr << "SentencePiece constructed" << std::endl;
    }
    if(mode=="all"||mode=="ort"){
        std::cerr << "Querying ORT version" << std::endl;
        std::cerr << "ONNX Runtime: " << OrtGetApiBase()->GetVersionString() << std::endl;
        std::cerr << "Constructing Ort::Env" << std::endl;
        Ort::Env env(ORT_LOGGING_LEVEL_WARNING,"current-link-probe");
        std::cerr << "Ort::Env constructed" << std::endl;
        Ort::SessionOptions options;
        options.SetIntraOpNumThreads(2);
        std::cerr << "SessionOptions configured" << std::endl;
    }
    std::cerr << "PASS: " << mode << " (no model inference)" << std::endl;
    return 0;
}
