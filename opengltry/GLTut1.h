#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>

class GLTut1 {
private:
	GLFWwindow* window;
	GLint width = 700, height = 500;
	const char* windowTitle;
	int bufferWidth, bufferHeight;
	bool createWindow();
	bool initGlew();
	bool initGlfw();
	void drawStuff();
	void drawWithIndexedArray();
public:
	GLTut1(const GLint, const GLint,const char*);
	~GLTut1();
	bool mainCycle();
};

