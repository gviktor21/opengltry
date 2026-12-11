#include "GLTut3d.h"
#include <gtc/matrix_transform.hpp>
#include <gtx/transform.hpp>

GLTut3d::GLTut3d(const GLint w_width, const GLint w_height, const char* title) : GLTutBase{ w_width, w_height , title } {}

GLTut3d::~GLTut3d() {
	glUseProgram(0);
	glDeleteProgram(this->shaderProgram);
	shapeData.cleanUp();
	delete this->shaderManager;
	delete this->camera;
	glDeleteBuffers(1, &vertexBuffer);
	glDeleteBuffers(1, &indexBuffer);
	glDeleteBuffers(1, &glTransfBuffer);
	glDeleteVertexArrays(1, &vao);
}

bool GLTut3d::mainCycle() {
	if (!(initGlfw() && createWindow() && initGlew())) {
		return false;
	}

	std::cout << glGetString(GL_VERSION) << std::endl;
	std::cout << glGetString(GL_RENDERER) << std::endl;
	glEnable(GL_DEPTH_TEST);
	this->shaderProgram = installShaders("./shaders/vertx1.shader", "./shaders/fragment1.shader");
	glUseProgram(this->shaderProgram);
	setupMVP();

	glfwSetWindowUserPointer(window, this);
	glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);
	glfwSetKeyCallback(window, key_callback);
	glfwSetCursorPosCallback(window, cursor_position_callback);
	createBuffers();
	double previousTime = glfwGetTime();
	int frameCount = 0;

	while (!glfwWindowShouldClose(window)) {
		countFps(frameCount, previousTime);
		glfwPollEvents();
		glClearColor(0.5f, 0.5f, 0.8f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		drawStuff();
		glfwSwapBuffers(window);
	}

	return true;
}

void GLTut3d::countFps(int& frameCount, double& previousTime) {
	// Measure speed
	double currentTime = glfwGetTime();
	frameCount++;
	// If a second has passed.
	if (currentTime - previousTime >= 1.0) {
		// Display the frame count here any way you want.
		std::cout << "FPS: " << frameCount << std::endl;
		frameCount = 0;
		previousTime = currentTime;
	}
}

void GLTut3d::createBuffers() {
	//vertex shader runs as number of vertexes
		//fragment shader runs number of fragments within the "*shape"
//uniform data same for every vertex
	glGenVertexArrays(1, &this->vao);
	glGenBuffers(1, &this->myBufferID);
	glGenBuffers(1, &this->indexBuffer);
	glViewport(0, 0, this->width, this->height);
	glGenBuffers(1, &this->glTransfBuffer);
	this->shapeData = ShapeGenerator::makeCube();

}

void GLTut3d::cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
	GLTut3d* app = static_cast<GLTut3d*>(glfwGetWindowUserPointer(window));
	Camera* camera =
		static_cast<GLTut3d*>(glfwGetWindowUserPointer(window))->getCamera();
	if (xpos < 50.0) {
		camera->rotateCamera(glm::radians(0.90f),glm::vec3(0.0f,1.0f,0.0f));
	}else if (xpos > app->width - 50) {
		camera->rotateCamera(glm::radians(-0.90f), glm::vec3(0.0f, 1.0f, 0.0f));
	}else if (ypos > app->height - 50) {
		camera->rotateCamera(glm::radians(-0.90f), glm::vec3(1.0f, 0.0f, 0.0f));
	}else if(ypos < 50){
		camera->rotateCamera(glm::radians(0.90f), glm::vec3(1.0f, 0.0f, 0.0f));
	}
}

void GLTut3d::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	Camera* camera =
		static_cast<GLTut3d*>(glfwGetWindowUserPointer(window))->getCamera();
	camera->printCamPoz();
	if (key == GLFW_KEY_W && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
		camera->moveForward();
	}
	else if (key == GLFW_KEY_S && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
		camera->moveBackward();
	}
	else if (key == GLFW_KEY_A && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
		camera->moveLeft();
	}
	else if (key == GLFW_KEY_D && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
		camera->moveRight();
	}
	else if (key == GLFW_KEY_LEFT_CONTROL && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
		camera->moveCamera(glm::vec3{ 0.0f,-0.1f,0.00f });
	}
	else if (key == GLFW_KEY_SPACE && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
		camera->moveCamera(glm::vec3{ 0.0f,0.1f,0.00f });
	}
}
void GLTut3d::setupMVP() {
	this->projectionMatrix = glm::perspective(glm::radians(60.0f), (float)this->width / (float)this->height, 0.1f, 10.0f);
}

void GLTut3d::drawStuff() {
	glBindVertexArray(this->vao);

	glBindBuffer(GL_ARRAY_BUFFER, this->myBufferID);
	glBufferData(GL_ARRAY_BUFFER, shapeData.vertexsize(), shapeData.vertices, GL_DYNAMIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (char*)(sizeof(float) * 3));

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, shapeData.indexSize(), shapeData.indices, GL_DYNAMIC_DRAW);
	GLuint indices = shapeData.numOfIndices;

	glBindBuffer(GL_ARRAY_BUFFER, this->glTransfBuffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(glm::mat4)*2, 0, GL_DYNAMIC_DRAW);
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

	this->modelTransformMatrix = glm::translate(this->projectionMatrix * camera->getWorldToViewMatrix(), glm::vec3(0.0f, 0.0f, -3.0f));
	glm::mat4 fulltransformMatrix1 = glm::rotate(modelTransformMatrix, glm::radians(65.0f), glm::vec3(1.0f, 0.0f, 0.0f));

	glm::mat4 translation2 = glm::translate(this->projectionMatrix * camera->getWorldToViewMatrix(), glm::vec3(2.0f, 1.0f, -5.0f));
	glm::mat4 fulltransformMatrix2 = glm::rotate(translation2, glm::radians(55.0f), glm::vec3(0.0f, 0.6f, 0.0f));
	glm::mat4 fulltranformMatrix[] = { fulltransformMatrix1, fulltransformMatrix2 };
	glBufferData(GL_ARRAY_BUFFER, sizeof(fulltranformMatrix), fulltranformMatrix, GL_DYNAMIC_DRAW);


	glDrawElementsInstanced(GL_TRIANGLES, indices, GL_UNSIGNED_SHORT, 0,2);
}

