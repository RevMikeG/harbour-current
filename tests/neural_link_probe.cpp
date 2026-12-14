#include <onnxruntime_cxx_api.h>
#include <sentencepiece_processor.h>
#include <iostream>
int main() {
    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "current-link-probe");
    Ort::SessionOptions options;
    options.SetIntraOpNumThreads(2);
    sentencepiece::SentencePieceProcessor tokenizer;
    std::cout << "ONNX Runtime: " << OrtGetApiBase()->GetVersionString() << "\n";
    std::cout << "SentencePiece constructed; model not loaded\n";
    return 0;
}
