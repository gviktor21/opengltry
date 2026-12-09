#include "GLTut1.h"
#include <iostream>


GLTut1::GLTut1(const GLint w_width, const GLint w_height, const char* title) : GLTutBase{ w_width, w_height , title } {}

GLTut1::~GLTut1() {
	glfwDestroyWindow(this->window);
	glfwTerminate();
	delete this->window;
	delete this->windowTitle;
	delete this->shaderManager;
}

bool GLTut1::mainCycle() {
	if (!(initGlfw() && createWindow() && initGlew())) {
		return false;
	}

	std::cout << glGetString(GL_VERSION) << std::endl;
	std::cout << glGetString(GL_RENDERER) << std::endl;
	glEnable(GL_DEPTH_TEST);
	installShaders("./shaders/vertx1.shader", "./shaders/fragment1.shader");
	//setupBufferForIncrementalDraw();
	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();
		glClearColor(0.5f, 0.5f, 0.8f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		drawWithIndexedArray();
		glfwSwapBuffers(window);
	}

	return true;
}

void GLTut1::drawStuff() {
	GLuint vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	GLfloat vertices[] =
		{ 0.0f,0.0f,
		+1.0f,1.0f,
		-1.0f,1.0f,
	0.0f,0.0f,
	-1.0f,-1.0f,
	1.0f,-1.0f };

	GLuint myBufferID;
	glGenBuffers(1, &myBufferID);
	glBindBuffer(GL_ARRAY_BUFFER, myBufferID);
	glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glViewport(0, 0, this->width, this->height);
	glDrawArrays(GL_TRIANGLES, 0, 6);
}
void GLTut1::drawWithIndexedArray() {

	//vertex shader runs as number of vertexes
	//fragment shader runs number of fragments within the "*shape"
	GLuint vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	GLfloat TRIANGLE_TWO_Z = 0.30f, TRIANGLE_THREE_Z = 0.60f;
	GLfloat vertices[] =
	{ 0.0f,0.0f,TRIANGLE_TWO_Z,
	0.0f,0.0f,1.0f,
	+1.0f,1.0f,TRIANGLE_TWO_Z,
	0.0f,1.0f,0.0f,
	-1.0f,1.0f,TRIANGLE_THREE_Z,
	1.0f,0.0f,0.0f,
	-1.0f,-1.0f,TRIANGLE_THREE_Z,
	1.0f,0.0f,0.0f,
	1.0f,-1.0f,TRIANGLE_TWO_Z,
	0.0f,1.0f,0.0f,
	0.5f,0.0f,TRIANGLE_THREE_Z,
	1.0f,0.0f,0.0f,
	};

	GLuint myBufferID;
	glGenBuffers(1, &myBufferID);
	glBindBuffer(GL_ARRAY_BUFFER, myBufferID);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float)*6, 0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (char*)(sizeof(float) * 3));

	GLushort indices[] = { 0,1,2, 0,3,4, 2,5,3 };
	GLuint indexBuffer;
	glGenBuffers(1, &indexBuffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
	glViewport(0, 0, this->width, this->height);
	glDrawElements(GL_TRIANGLES, 9, GL_UNSIGNED_SHORT,0);
}
void GLTut1::setupBufferForIncrementalDraw() {
	GLuint vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	GLuint myBufferID;
	glGenBuffers(1, &myBufferID);
	glBindBuffer(GL_ARRAY_BUFFER, myBufferID);
	glBufferData(GL_ARRAY_BUFFER, 1000, NULL, GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (char*)(sizeof(float) * 3));

}
void GLTut1::drawIncremental() {
	if (numTriangles > 20) {
		return;
	}
	GLfloat incrementX = 0.1f;
	GLfloat thisX = 1.0f - incrementX * this->numTriangles;
	GLuint triangleByteSize = sizeof(float) * 3 * 6;
	GLfloat triangleCoords[] =
	{ thisX,1.0f,0.0f,
	1.0f ,0.0f,0.0f,
	thisX, 0.0f, 0.0f,
	1.0f,0.0f,0.0f,
	thisX+incrementX,1.0f,0.0f,
	1.0f,0.0f,0.0f };
	glBufferSubData(GL_ARRAY_BUFFER, triangleByteSize * numTriangles, triangleByteSize,triangleCoords);
	++numTriangles;
	glDrawArrays(GL_TRIANGLES, 0, numTriangles * 3);
}
