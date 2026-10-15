#ifndef MATRIX4X4_HPP
#define MATRIX4X4_HPP

#include "Vector4D.hpp"
#include<cstddef>

class Matrix4x4 {
public:
    Matrix4x4();
    explicit Matrix4x4(const float values[4][4]);

    static Matrix4x4 identity();
    
    static Matrix4x4 translation(float x, float y, float z);

    static Matrix4x4 rotationX(float radians);
    static Matrix4x4 rotationY(float radians);
    static Matrix4x4 rotationZ(float radians);

    static Matrix4x4 scaling(float x, float y, float z);


    float& at(size_t row, size_t col);
    float at(size_t row, size_t col) const;

    Matrix4x4 operator*(const Matrix4x4& other) const;
    Vector4D operator*(const Vector4D& vector) const;

    bool operator==(const Matrix4x4& other) const;

private:
    float values[4][4];
};

#endif