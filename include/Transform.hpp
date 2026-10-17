#ifndef TRANSFORM_HPP
#define TRANSFORM_HPP

#include "Vector4D.hpp"
#include "Matrix4x4.hpp"

class Transform {
public:
    Transform();

    void setPosition(const Vector4D& position);
    void setRotation(const Vector4D& rotation);
    void setScale(const Vector4D& scale);

    const Vector4D& getPosition() const;
    const Vector4D& getRotation() const;
    const Vector4D& getScale() const;

    Matrix4x4 getModelMatrix() const;

private:
    Vector4D position;
    Vector4D rotation;
    Vector4D scale;
};

#endif