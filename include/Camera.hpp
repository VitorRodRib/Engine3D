#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "Vector4D.hpp"
#include "Matrix4x4.hpp"

class Camera {
public:
    Camera();

    // Posição e rotação
    void setPosition(const Vector4D& position);
    void setRotation(const Vector4D& rotation);

    const Vector4D& getPosition() const;
    const Vector4D& getRotation() const;

    // Velocidade
    void setCameraSpeed(const float speed);

    const float getCameraSpeed() const;

    // Vetores auxiliares
    const Vector4D& getRight() const;
    const Vector4D& getUp() const;
    const Vector4D& getLook() const;

    void updateVectors();

    // Perspectiva
    void setPerspective(
        float fovRadians,
        float aspectRatio,
        float nearPlane,
        float farPlane
    );

    Matrix4x4 getViewMatrix() const;
    Matrix4x4 getProjectionMatrix() const;

private:
    Vector4D position;
    Vector4D rotation;

    Vector4D right;
    Vector4D up;
    Vector4D look;

    float fovRadians;
    float aspectRatio;
    float nearPlane;
    float farPlane;

    float cameraSpeed;
};

#endif