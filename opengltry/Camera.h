#pragma once
#include <glm.hpp>
#include <GLFW/glfw3.h>
class Camera {
private:
	glm::vec3 position;
	glm::vec3 lookAt;
	const glm::vec3 UP;
	const float MOVEMENT_SPEED = 0.1f;
public:
	Camera();
	~Camera() = default;
	glm::mat4 getWorldToViewMatrix() const;
	void moveCamera(glm::vec3 moveVector);
	void moveForward();
	void moveBackward();
	void moveLeft();
	void moveRight();

	void rotateCamera(float angle,glm::vec3 axis);
	void printCamPoz();
};

 