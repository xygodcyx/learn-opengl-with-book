#pragma once

#include <string>
class Shader {
 public:
  // program ID
  unsigned int ID;
  unsigned int vertID, fragID;
  Shader(const char* vertPath, const char* fragPath);
  // 编译shader
  void complie(const char* vertSource, const char* fragSource);
  // 创建program
  void create();
  // 激活program
  void use();
  // 设置glUniformXXX
  void setBool(const std::string& name, bool value) const;
  void setInt(const std::string& name, int value) const;
  void setFloat(const std::string& name, float value) const;
  float getFloat(const std::string& name) const;
  void set4Float(const std::string& name, float value0, float value1, float value2,
                 float value3) const;
};
