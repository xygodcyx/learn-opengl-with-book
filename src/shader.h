#pragma once

#include <string>
class Shader {
 public:
  // program ID
  unsigned int ID;
  unsigned int vertID, fragID;
  Shader(const char* vertPath, const char* fragPath);
  // 编译shader
  void complie();
  // 创建program
  void create();
  // 激活program
  void use();
  // 设置glUniformXXX
  void setBool(std::string& name, bool value) const;
  void setInt(std::string& name, int value) const;
  void setFloat(std::string& name, float value) const;
};
