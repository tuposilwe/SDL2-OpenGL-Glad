#include "Camera.hpp"

Camera::Camera() {
    myEye = glm::vec3(0.0f, 0.0f, 0.0f);
    // Assume we are looking out into the world
    // NOTE: This is along '-z', because otherwise,we'd be looking behind us.
    mViewDirection = glm::vec3(0.0f, 0.0f, -1.0f);
    mUpVector = glm::vec3(0.0f, 1.0f, 0.0f);
}

glm::mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(myEye, mViewDirection, mUpVector);
}

void Camera::MoveForward(float speed) {
    myEye.z += speed;
};
void Camera::MoveBackward(float speed) {
    myEye.z -= speed;
};
void Camera::MoveLeft(float speed) {
};
void Camera::MoveRight(float speed) {
};