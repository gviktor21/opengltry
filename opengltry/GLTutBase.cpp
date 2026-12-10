#include "GLTutBase.h"

bool GLTutBase::createWindow() {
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

GLTutBase::GLTutBase(const GLint w_width, const GLint w_height, const char* title) : width{ w_width }, height{ w_height }, windowTitle{ title } {}

GLTutBase::~GLTutBase() {
	glfwDestroyWindow(this->window);
	glfwTerminate();
	delete this->window;
	delete this->windowTitle;
	delete this->shaderManager;
}

bool GLTutBase::initGlfw() {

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

bool GLTutBase::initGlew() {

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

bool GLTutBase::mainCycle() {
	if (!(initGlfw() && createWindow() && initGlew())) {
		return false;
	}

	std::cout << glGetString(GL_VERSION) << std::endl;
	std::cout << glGetString(GL_RENDERER) << std::endl;
	glEnable(GL_DEPTH_TEST);
	installShaders("./shaders/vertx1.shader", ". / shaders / fragment1.shader");
	//setupBufferForIncrementalDraw();
	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();
		glClearColor(0.5f, 0.5f, 0.8f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		drawStuff();
		glfwSwapBuffers(window);
	}

	return true;
}

void GLTutBase::drawStuff() {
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
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glViewport(0, 0, this->width, this->height);
	glDrawArrays(GL_TRIANGLES, 0, 6);
}

GLuint GLTutBase::installShaders(const char* vertPath, const char* fragPath) {

	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

	try {
		//vertex shader
		std::string shd1 = this->shaderManager->loadShaderStr(vertPath);
		const char* shaderCode = shd1.c_str();
		const char* adapter[1];
		adapter[0] = shaderCode;
		glShaderSource(vertexShader, 1, adapter, 0);

		//fragment shader
		std::string shd2 = this->shaderManager->loadShaderStr(fragPath);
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

		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

		return program;

	}
	catch (const FileNotFoundException& fne) {
		std::cerr << "Shader not found" << std::endl;
	}

}