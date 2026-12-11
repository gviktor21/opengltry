#pragma once
#include "GLTutBase.h"
#include "shapes/ShapeGenerator.h"
#include "Camera.h"

class GLTut3d : public GLTutBase  {

private:
	glm::mat4 modelTransformMatrix = {};
	glm::mat4 projectionMatrix = {};
	GLuint shaderProgram;
	Camera* camera= new Camera();
	GLuint vao;
	GLuint myBufferID;
	GLuint vertexBuffer;
	GLuint indexBuffer;
	GLuint glTransfBuffer;
	ShapeData shapeData;
	void createBuffers();
	void drawStuff();
	void setupMVP();
public:
	GLTut3d(const GLint, const GLint, const char*);
	~GLTut3d();
	bool mainCycle();
	void countFps(int& frameCount, double& previousTime);
	Camera* getCamera() { return this->camera; }
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
};

