#pragma once

#include <string>

inline char infoLog[512];

bool read_file_content(const char* path, std::string& out);
int glCheckShaderError(unsigned int shader);
int glCheckProgramError(unsigned int program);

inline unsigned int glCheckError_(const char* file, int line);
#define glCheckError() glCheckError_(__FILE__, __LINE__ - 1);
