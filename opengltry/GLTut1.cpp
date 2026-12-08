#include "GLTut1.h"
#include <iostream>

bool GLTut1::createWindow() {
	this->window = glfwCreateWindow(this->width, this->height, this->windowTitle, NULL, NULL);
	if (!this->window) {
		std::cout << "Window creation failed" << std::endl;
		glfwTerminate();
		return false;
	}

	glfwGetFramebufferSize(this->window, &this->bufferWidth, &this->bufferHeight);
	glfwMakeContextCurrent(this->window);

	return true;

}

GLTut1::GLTut1(const GLint w_width, const GLint w_height,const char* title) : width{ w_width }, height{ w_height }, windowTitle{title} {}

GLTut1::~GLTut1() {
	glfwDestroyWindow(this->window);
	glfwTerminate();
	delete this->window;
	delete this->windowTitle;
	delete this->shaderManager;
}

bool GLTut1::initGlfw() {

	if (!glfwInit()) {
		std::cout << "GLFW initialization failed" << std::endl;
		glfwTerminate();
		return false;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	return true;
}

bool GLTut1::initGlew() {

	glewExperimental = GL_TRUE;

	if (glewInit() != GLEW_OK) {
		std::cout << "Glew init failed" << std::endl;
		glfwDestroyWindow(this->window);
		glfwTerminate();
		return false;
	}
	return true;
	glViewport(0, 0, this->bufferWidth, this->bufferHeight);
}

bool GLTut1::mainCycle() {
	if (!(initGlfw() && createWindow() && initGlew())) {
		return false;
	}

	std::cout << glGetString(GL_VERSION) << std::endl;
	std::cout << glGetString(GL_RENDERER) << std::endl;
	glEnable(GL_DEPTH_TEST);
	installShaders();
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
void GLTut1::installShaders() {

	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

	try {
		//vertex shader
		std::string shd1 = this->shaderManager->loadShaderStr("./shaders/vertx1.shader");
		const char* shaderCode = shd1.c_str();
		const char* adapter[1];
		adapter[0] = shaderCode;
		glShaderSource(vertexShader,1,adapter,0);

		//fragment shader
		std::string shd2 = this->shaderManager->loadShaderStr("./shaders/fragment1.shader");
		const char* shaderCode2 = shd2.c_str();
		adapter[0] = shaderCode2;
		glShaderSource(fragmentShader, 1, adapter, 0);

		shaderManager->compileShader(vertexShader);
		shaderManager->compileShader(fragmentShader);
		
		GLuint program = glCreateProgram();
		glAttachShader(program, vertexShader);
		glAttachShader(program, fragmentShader);
		shaderManager->linkProgram(program);
		glUseProgram(program);

	}catch (const FileNotFoundException& fne) {
			std::cerr << "Shader not found" << std::endl;
	}

}