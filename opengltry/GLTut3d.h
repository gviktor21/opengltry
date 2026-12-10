#pragma once
#include "GLTutBase.h"
#include "shapes/ShapeGenerator.h"

class GLTut3d : public GLTutBase  {

private:
	glm::mat4 modelTransformMatrix = {};
	glm::mat4 projectionMatrix = {};
	GLuint shaderProgram;

	void drawStuff();
	void setupMVP();
public:
	GLTut3d(const GLint, const GLint, const char*);
	~GLTut3d();
	bool mainCycle();
};

