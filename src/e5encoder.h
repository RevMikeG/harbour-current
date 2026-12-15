#pragma once
#include "semantic.h"
#include <memory>
#include <string>
#include <cstdint>
class E5Encoder {
public:
 E5Encoder();
 ~E5Encoder();
 E5Encoder(const E5Encoder&)=delete;
 E5Encoder& operator=(const E5Encoder&)=delete;
 bool load(const std::string &model,const std::string &tokenizer,std::string &error);
 bool ready() const;
 std::vector<int64_t> tokenIds(const std::string &headline,std::string &error);
 Semantic::Vector encode(const std::string &headline,std::string &error);
private:
 struct Impl;
 std::unique_ptr<Impl> impl;
};
