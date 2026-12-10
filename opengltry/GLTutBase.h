#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "ShaderManager.h"
#include "glm.hpp"

class GLTutBase {

private:

protected:
	GLFWwindow* window;
	ShaderManager* shaderManager{};
	GLint width = 700, height = 500;
	const char* windowTitle;
	int bufferWidth, bufferHeight;

	bool createWindow();
	bool initGlew();
	bool initGlfw();
	GLuint installShaders(const char* vertPath, const char* fragPath);
public:
	GLTutBase(const GLint, const GLint, const char*);
	~GLTutBase();
	virtual bool mainCycle()=0;
	virtual void drawStuff();

};