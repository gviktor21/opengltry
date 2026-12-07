#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "ShaderManager.h"

class GLTut1 {
private:
	GLFWwindow* window;
	ShaderManager* shaderManager{};
	GLint width = 700, height = 500;
	const char* windowTitle;
	int bufferWidth, bufferHeight;
	bool createWindow();
	bool initGlew();
	bool initGlfw();
	void drawStuff();
	void drawWithIndexedArray();
	void installShaders();
public:
	GLTut1(const GLint, const GLint,const char*);
	~GLTut1();
	bool mainCycle();
};

