#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "ShaderManager.h"
#include "GLTutBase.h"

class GLTut1 : public GLTutBase {
private:
	int numTriangles = 0;

	void drawStuff();
	void drawWithIndexedArray();
	void setupBufferForIncrementalDraw();
	void drawIncremental();
public:
	GLTut1(const GLint, const GLint,const char*);
	~GLTut1();
	bool mainCycle();
};

