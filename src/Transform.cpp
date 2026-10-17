#include "Transform.hpp"

Transform::Transform() {
    position = Vector4D(0.0f, 0.0f, 0.0f);
    rotation = Vector4D(0.0f, 0.0f, 0.0f);
    scale = Vector4D(0.0f, 0.0f, 0.0f);
}

void Transform::setPosition(const Vector4D& position) {
    this->position = position;
}

void Transform::setRotation(const Vector4D& rotation) {
    this->rotation = rotation;
}

void Transform::setScale(const Vector4D& scale) {
    this->scale = scale;
}

const Vector4D& Transform::getPosition() const {
    return position;
}

const Vector4D& Transform::getRotation() const {
    return rotation;
}

const Vector4D& Transform::getScale() const {
    return scale;
}

Matrix4x4 Transform::getModelMatrix() const {
    Matrix4x4 translationMatrix = Matrix4x4::translation(position.x, position.y, position.z);

    Matrix4x4 rotationXMatrix = Matrix4x4::rotationX(rotation.x);
    Matrix4x4 rotationYMatrix = Matrix4x4::rotationY(rotation.y);
    Matrix4x4 rotationZMatrix = Matrix4x4::rotationZ(rotation.z);

    Matrix4x4 finalRotationMatrix = rotationZMatrix * rotationYMatrix * rotationXMatrix;

    Matrix4x4 scalingMatrix = Matrix4x4::scaling(scale.x, scale.y, scale.z);

    return translationMatrix * finalRotationMatrix * scalingMatrix;
}

