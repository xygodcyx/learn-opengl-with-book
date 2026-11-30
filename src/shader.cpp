#include "shader.h"

#include <fstream>
#include <iostream>
#include <sstream>

#include "utils.h"

void Shader::complie() {
}

void Shader::create() {
}

Shader::Shader(const char* vertPath, const char* fragPath) {
  // 获取源码
  std::string vertCode, fragCode;
  if (!read_file_content(vertPath, vertCode)) {
    std::cout << "ERROR: CANT READ SHADER SOURCE" << vertPath << std::endl;
  }
  if (!read_file_content(fragPath, fragCode)) {
    std::cout << "ERROR: CANT READ SHADER SOURCE" << fragPath << std::endl;
  }
  // 编译
};
