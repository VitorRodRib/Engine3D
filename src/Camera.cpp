#include "Camera.hpp"
#include <cmath>
#include <stdexcept>

namespace {
    constexpr float PI = 3.14159265358979323846f;
}

Camera::Camera() {
    position    = Vector4D(0.0f, 0.0f, 0.0f, 1.0f);
    rotation    = Vector4D();
    fovRadians  = PI / 3.0f;
    aspectRatio = 16.0f / 9.0f;
    nearPlane   = 0.1f;
    farPlane    = 1000.0f;
    
    updateVectors();
}

void Camera::setPosition(const Vector4D& position) {
    this->position = position;
}

void Camera::setRotation(const Vector4D& rotation) {
    this->rotation = rotation;

    updateVectors();
}

const Vector4D& Camera::getPosition() const {
    return position;
}

const Vector4D& Camera::getRotation() const {
    return rotation;
}

void Camera::setCameraSpeed(const float speed) {
    this->cameraSpeed = speed;
}

const float Camera::getCameraSpeed() const {
    return cameraSpeed;
}

const Vector4D& Camera::getRight() const {
    return right;
}

const Vector4D& Camera::getUp() const {
    return up;
}

const Vector4D& Camera::getLook() const {
    return look;
}

void Camera::updateVectors() {
    const float pitch = rotation.x;
    const float yaw   = rotation.y;
    const float roll  = rotation.z;

    const Matrix4x4 rotationMatrix = 
        Matrix4x4::rotationY(yaw) *
        Matrix4x4::rotationX(pitch) *
        Matrix4x4::rotationZ(roll);

    right = rotationMatrix * Vector4D(1.0f, 0.0f, 0.0f, 0.0f);
    up    = rotationMatrix * Vector4D(0.0f, 1.0f, 0.0f, 0.0f);
    look  = rotationMatrix * Vector4D(0.0f, 0.0f, -1.0f, 0.0f);
}

void Camera::setPerspective(
    float fovRadians,
    float aspectRatio,
    float nearPlane,
    float farPlane
) {
    if(
        !std::isfinite(fovRadians)  ||
        !std::isfinite(aspectRatio) ||
        !std::isfinite(nearPlane)   ||
        !std::isfinite(farPlane)
    ) {
        throw std::invalid_argument(
            "Camera perspective parameters must be finite."
        );
    }

    if(fovRadians <= 0.0f || fovRadians >= PI)
        throw std::invalid_argument(
            "FOV must be between 0 and PI radians."
        );

    if(aspectRatio <= 0.0f)
        throw std::invalid_argument(
            "Aspect ratio must be greater than 0."
        );

    if(nearPlane <= 0.0f)
        throw std::invalid_argument(
            "Near plane must be greater than 0."
        );

    if(farPlane <= nearPlane)
        throw std::invalid_argument(
            "Far plane must be greater than near plane."
        );


    this->fovRadians  = fovRadians;
    this->aspectRatio = aspectRatio;
    this->nearPlane   = nearPlane;
    this->farPlane    = farPlane;
}

Matrix4x4 Camera::getViewMatrix() const {
    Matrix4x4 viewMatrix;

    viewMatrix.at(0, 0) = right.x;
    viewMatrix.at(0, 1) = right.y;
    viewMatrix.at(0, 2) = right.z;
    viewMatrix.at(0, 3) = -(right.x * position.x +
                            right.y * position.y +
                            right.z * position.z);

    viewMatrix.at(1, 0) = up.x;
    viewMatrix.at(1, 1) = up.y;
    viewMatrix.at(1, 2) = up.z;
    viewMatrix.at(1, 3) = -(up.x * position.x +
                            up.y * position.y +
                            up.z * position.z);

    viewMatrix.at(2, 0) = -look.x;
    viewMatrix.at(2, 1) = -look.y;
    viewMatrix.at(2, 2) = -look.z;
    viewMatrix.at(2, 3) = position.x * look.x +
                          position.y * look.y +
                          position.z * look.z;

    return viewMatrix;
}

Matrix4x4 Camera::getProjectionMatrix() const {
    Matrix4x4 projectionMatrix = Matrix4x4();

    const float tanHalfFov = tan(fovRadians / 2.0f);

    projectionMatrix.at(0, 0) = 1.0f / (aspectRatio * tanHalfFov);
    projectionMatrix.at(1, 1) = 1.0f / tanHalfFov;
    projectionMatrix.at(2, 2) = -(farPlane + nearPlane) / (farPlane - nearPlane);
    projectionMatrix.at(2, 3) = -(2 * farPlane * nearPlane) / (farPlane - nearPlane);
    projectionMatrix.at(3, 2) = -1.0f;
    projectionMatrix.at(3, 3) = 0.0f;

    return projectionMatrix;
}



