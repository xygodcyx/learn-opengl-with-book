#include "shader.h"

#include <iostream>

#include "glad/glad.h"
#include "utils.h"

void Shader::complie(const char* vertSource, const char* fragSource) {
  this->vertID = glCreateShader(GL_VERTEX_SHADER);
  this->fragID = glCreateShader(GL_FRAGMENT_SHADER);

  glShaderSource(this->vertID, 1, &vertSource, NULL);
  glCompileShader(this->vertID);

  glShaderSource(this->fragID, 1, &fragSource, NULL);
  glCompileShader(this->fragID);

  glCheckShaderError(this->vertID);
  glCheckShaderError(this->fragID);
}

void Shader::create() {
  this->ID = glCreateProgram();
  glAttachShader(this->ID, this->vertID);
  glAttachShader(this->ID, this->fragID);

  glLinkProgram(this->ID);

  glDeleteShader(this->vertID);
  glDeleteShader(this->fragID);

  glCheckProgramError(this->ID);
}

Shader::Shader(const char* vertPath, const char* fragPath) {
  // 读取源码
  std::string vertCode, fragCode;
  if (!read_file_content(vertPath, vertCode)) {
    std::cout << "ERROR: CANT READ SHADER SOURCE" << vertPath << std::endl;
  }
  if (!read_file_content(fragPath, fragCode)) {
    std::cout << "ERROR: CANT READ SHADER SOURCE" << fragPath << std::endl;
  }
  // 编译
  this->complie(vertCode.c_str(), fragCode.c_str());
  // 创建
  this->create();
};

void Shader::use() {
  glUseProgram(this->ID);
}

void Shader::setBool(const std::string& name, bool value) const {
  unsigned int location = glGetUniformLocation(this->ID, name.c_str());
  glUniform1i(location, value);
}
void Shader::setInt(const std::string& name, int value) const {
  unsigned int location = glGetUniformLocation(this->ID, name.c_str());
  glUniform1i(location, value);
}
void Shader::setFloat(const std::string& name, float value) const {
  unsigned int location = glGetUniformLocation(this->ID, name.c_str());
  glUniform1f(location, value);
}
void Shader::set4Float(const std::string& name, float value0, float value1, float value2,
                       float value3) const {
  unsigned int location = glGetUniformLocation(this->ID, name.c_str());
  glUniform4f(location, value0, value1, value2, value3);
}
