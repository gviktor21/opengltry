#include "Camera.h"
#include <gtc/matrix_transform.hpp>
#include <iostream>

Camera::Camera() : position{ 0.0f,0.0f,0.0f }, lookAt{ 0.0f,0.0f,-1.0f }, UP{ 0.0f,1.0f,0.0f } {}

glm::mat4 Camera::getWorldToViewMatrix() const {
	return glm::lookAt(this->position,this->position + this->lookAt, UP);

}

void Camera::printCamPoz() {
	std::cout << "( " << position.x << ", " << position.y << ", " << position.z << " )" << std::endl;
}
void Camera::moveCamera(glm::vec3 moveVector) {
	this->position = this->position + moveVector;
}
void Camera::moveForward() {
	this->position += MOVEMENT_SPEED * glm::normalize(this->lookAt);

}
void Camera::moveBackward() {
	this->position -= MOVEMENT_SPEED * glm::normalize(this->lookAt);

}
void Camera::moveLeft() {
	glm::vec3 direction = glm::cross(this->lookAt, this->UP);
	this->position -= glm::normalize(direction) * MOVEMENT_SPEED;
	//right
}
void Camera::moveRight() {
	//right
	glm::vec3 direction = glm::cross(this->lookAt, this->UP);
	this->position += glm::normalize(direction) * MOVEMENT_SPEED;
}
void Camera::rotateCamera(float angle,glm::vec3 axis) {
	glm::mat4 rot =
		glm::rotate(glm::mat4(1.0f),angle, axis);

	this->lookAt = glm::normalize(glm::vec3(rot * glm::vec4(this->lookAt, 1.0f)));
}