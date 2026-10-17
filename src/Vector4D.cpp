#include "Vector4D.hpp"
#include <cmath>

Vector4D::Vector4D() {
    this->x = 0.0f;
    this->y = 0.0f;
    this->z = 0.0f;
    this->w = 0.0f;
}

Vector4D::Vector4D(float x, float y, float z, float w) {
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

Vector4D Vector4D::operator +(const Vector4D &other) const {
    return Vector4D(
        x + other.x,
        y + other.y,
        z + other.z,
        w + other.w
    );
}

Vector4D Vector4D::operator -(const Vector4D &other) const {
    return Vector4D(
        x - other.x,
        y - other.y,
        z - other.z,
        w - other.w
    );
}

Vector4D Vector4D::operator *(float scalar) const {
    return Vector4D(
        x * scalar,
        y * scalar,
        z * scalar,
        w * scalar
    );
}

Vector4D& Vector4D::operator +=(const Vector4D &other) {
    x += other.x;
    y += other.y;
    z += other.z;
    w += other.w;

    return *this;
}

bool Vector4D::operator ==(const Vector4D &other) const {
    return (
        x == other.x &&
        y == other.y &&
        z == other.z &&
        w == other.w
    );
}

float Vector4D::dot(const Vector4D &other) const {
    return (
        x * other.x +
        y * other.y +
        z * other.z +
        w * other.w
    );
}

Vector4D Vector4D::cross(const Vector4D &other) const {
    return Vector4D(
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x,
        0.0f
    );
}

float Vector4D::length() const {
    return sqrt(
        x * x +
        y * y +
        z * z
    );
}

Vector4D Vector4D::normalized() const {
    float len = length();

    return Vector4D(
        x / len,
        y / len,
        z / len,
        w 
    );
}