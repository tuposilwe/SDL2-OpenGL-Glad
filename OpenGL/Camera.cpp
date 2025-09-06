#include "Camera.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/rotate_vector.hpp> 
#include <glm/ext.hpp>
#include<iostream>

Camera::Camera() {
    myEye = glm::vec3(0.0f, 0.0f, 0.0f);
    // Assume we are looking out into the world
    // NOTE: This is along '-z', because otherwise,we'd be looking behind us.
    mViewDirection = glm::vec3(0.0f, 0.0f, -1.0f);
    mUpVector = glm::vec3(0.0f, 1.0f, 0.0f);
}

glm::mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(myEye, myEye + mViewDirection, mUpVector);
}

void Camera::SetProjectionMatrix(
    float fovy,
	float aspect,
    float near,
    float far
    ) {
    mProjectionMatrix = glm::perspective(fovy,aspect,near,far);


}

glm::mat4 Camera::GetProjectionMatrix() const{
    return mProjectionMatrix;
};

void Camera::MouseLook(int mouseX, int mouseY) {
    std::cout << "mouse: " << mouseX << "," << mouseY << std::endl;
    glm::vec2  currentMouse = glm::vec2(mouseX, mouseY);
   
   static bool firstLook = true;
    if (firstLook) {
        mOldMousePosition = currentMouse;
        firstLook = false;
    }

    glm::vec2 mouseDelta = mOldMousePosition - currentMouse;

    float mX = mouseX;
    mViewDirection = glm::rotate(mViewDirection, glm::radians(mouseDelta.x), mUpVector);

    mOldMousePosition = currentMouse;
}

void Camera::MoveForward(float speed) {
    myEye += mViewDirection * speed;
};
void Camera::MoveBackward(float speed) {
    myEye -= mViewDirection * speed;
};
void Camera::MoveLeft(float speed) {
    glm::vec3 rightVector = glm::cross(mViewDirection, mUpVector);
    myEye -= (rightVector * speed);
};
void Camera::MoveRight(float speed) {
    glm::vec3 rightVector = glm::cross(mViewDirection, mUpVector);
    myEye += (rightVector * speed);
};