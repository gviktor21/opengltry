#pragma once
#include <iostream>
#include <GL/glew.h>

class FileNotFoundException {};
class ShaderManager {
private:
public:
	std::string loadShaderStr(const char* url);
	bool compileShader(GLuint shader);
	bool linkProgram(GLuint program);
};