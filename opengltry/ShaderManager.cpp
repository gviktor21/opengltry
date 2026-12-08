#include <fstream>
#include <sstream>
#include <string>
#include "ShaderManager.h"

std::string ShaderManager::loadShaderStr(const char* filename) {
	std::fstream shaderFile{ filename,std::ios::in };
	if (!shaderFile) {
		throw FileNotFoundException();
	}
	std::stringstream ss;
	ss << shaderFile.rdbuf();
	return ss.str();
}

bool ShaderManager::compileShader(GLuint shader) {
	glCompileShader(shader);
	int success;

	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

	if (!success) {
		char infoLog[512];
		glGetShaderInfoLog(shader, 512, nullptr, infoLog);

		std::cerr << "Shader compilation failed:\n"
			<< infoLog << std::endl;
		return false;
	}
	return true;
}

bool ShaderManager::linkProgram(GLuint program) {
	glLinkProgram(program);

	GLint success;
	glGetProgramiv(program, GL_LINK_STATUS, &success);

	if (!success) {
		char infoLog[512];
		glGetProgramInfoLog(program, 512, nullptr, infoLog);

		std::cerr << "Program linking failed:\n"
			<< infoLog << std::endl;
		return false;
	}
	return true;
}