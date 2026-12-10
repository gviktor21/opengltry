#include "GLTut3d.h"
#include <gtc/matrix_transform.hpp>
#include <gtx/transform.hpp>

GLTut3d::GLTut3d(const GLint w_width, const GLint w_height, const char* title) : GLTutBase{ w_width, w_height , title } {}

GLTut3d::~GLTut3d() {
	glUseProgram(0);
	glDeleteProgram(this->shaderProgram);
	glfwDestroyWindow(this->window);
	glfwTerminate();
	delete this->window;
	delete this->windowTitle;
	delete this->shaderManager;
}

bool GLTut3d::mainCycle() {
	if (!(initGlfw() && createWindow() && initGlew())) {
		return false;
	}

	std::cout << glGetString(GL_VERSION) << std::endl;
	std::cout << glGetString(GL_RENDERER) << std::endl;
	glEnable(GL_DEPTH_TEST);
	this->shaderProgram = installShaders("./shaders/vertx1.shader", "./shaders/fragment1.shader");
	setupMVP();

	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();
		glClearColor(0.5f, 0.5f, 0.8f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		drawStuff();
		glfwSwapBuffers(window);
	}

	return true;
}

void GLTut3d::setupMVP() {
	this->projectionMatrix = glm::perspective(glm::radians(60.0f), (float)this->width / (float)this->height, 0.1f, 10.0f);
}

void GLTut3d::drawStuff() {
	//vertex shader runs as number of vertexes
		//fragment shader runs number of fragments within the "*shape"
//uniform data same for every vertex
	GLuint vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	ShapeData shapeData = ShapeGenerator::makeCube();


	GLuint myBufferID;
	glGenBuffers(1, &myBufferID);
	glBindBuffer(GL_ARRAY_BUFFER, myBufferID);
	glBufferData(GL_ARRAY_BUFFER, shapeData.vertexsize(), shapeData.vertices, GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (char*)(sizeof(float) * 3));

	GLuint indexBuffer;
	glGenBuffers(1, &indexBuffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, shapeData.indexSize(), shapeData.indices, GL_STATIC_DRAW);
	glViewport(0, 0, this->width, this->height);
	GLuint indices = shapeData.numOfIndices;

	GLuint glTransfBuffer;
	glGenBuffers(1, &glTransfBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, glTransfBuffer);

	this->modelTransformMatrix = glm::translate(this->projectionMatrix, glm::vec3(0.0f, 0.0f, -3.0f));
	glm::mat4 fulltransformMatrix = glm::rotate(modelTransformMatrix, glm::radians(65.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	glm::mat4 translation2 = glm::translate(this->projectionMatrix, glm::vec3(2.0f, 1.0f, -5.0f));
	glm::mat4 fulltransformMatrix2 = glm::rotate(translation2, glm::radians(55.0f), glm::vec3(0.0f, 0.6f, 0.0f));
	glm::mat4 fulltranformMatrix[] = { fulltransformMatrix, fulltransformMatrix2 };

	glBufferData(GL_ARRAY_BUFFER, sizeof(fulltranformMatrix), fulltranformMatrix, GL_STATIC_DRAW);
	glVertexAttribPointer(2,4,GL_FLOAT,GL_FALSE,sizeof(glm::mat4), (void*)(sizeof(float) * 0));
	glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(sizeof(float) * 4));
	glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(sizeof(float) * 8));
	glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(sizeof(float) * 12));
	glEnableVertexAttribArray(2);
	glEnableVertexAttribArray(3);
	glEnableVertexAttribArray(4);
	glEnableVertexAttribArray(5);
	glVertexAttribDivisor(2, 1);
	glVertexAttribDivisor(3, 1);
	glVertexAttribDivisor(4, 1);
	glVertexAttribDivisor(5, 1);
	glDrawElementsInstanced(GL_TRIANGLES, indices, GL_UNSIGNED_SHORT, 0,2);

	shapeData.cleanUp();
}

