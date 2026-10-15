#include "Matrix4x4.hpp"

#include <stdexcept>
#include <cmath>

Matrix4x4::Matrix4x4() : values{
    {1, 0, 0, 0},
    {0, 1, 0, 0},
    {0, 0, 1, 0},
    {0, 0, 0, 1}
} {
}

Matrix4x4::Matrix4x4(const float values[4][4]) {
    for(size_t row = 0; row < 4; row++) {
        for(size_t col = 0; col < 4; col++)
            this->values[row][col] = values[row][col];
    }
}

Matrix4x4 Matrix4x4::identity()
{
    return Matrix4x4();
}

Matrix4x4 Matrix4x4::translation(float x, float y, float z) {
    Matrix4x4 trans_matrix = Matrix4x4();

    trans_matrix.at(0, 3) = x;
    trans_matrix.at(1, 3) = y;
    trans_matrix.at(2, 3) = z;

    return trans_matrix;
}

Matrix4x4 Matrix4x4::rotationX(float radians) {
    Matrix4x4 rotx_matrix = Matrix4x4();

    rotx_matrix.at(1, 1) = cos(radians);
    rotx_matrix.at(1, 2) = -sin(radians);
    rotx_matrix.at(2, 1) = -rotx_matrix.at(1, 2);
    rotx_matrix.at(2, 2) = rotx_matrix.at(1, 1);

    return rotx_matrix;
}

Matrix4x4 Matrix4x4::rotationY(float radians) {
    Matrix4x4 roty_matrix = Matrix4x4();

    roty_matrix.at(0, 0) = cos(radians);
    roty_matrix.at(0, 2) = sin(radians);
    roty_matrix.at(2, 0) = -roty_matrix.at(2, 0);
    roty_matrix.at(2, 2) = roty_matrix.at(0, 0);

    return roty_matrix;
}

Matrix4x4 Matrix4x4::rotationZ(float radians) {
    Matrix4x4 rotz_matrix = Matrix4x4();

    rotz_matrix.at(0, 0) = cos(radians);
    rotz_matrix.at(0, 1) = -sin(radians);
    rotz_matrix.at(1, 0) = -rotz_matrix.at(0, 1);
    rotz_matrix.at(1, 1) = rotz_matrix.at(0, 0);

    return rotz_matrix;
}

Matrix4x4 Matrix4x4::scaling(float x, float y, float z) {
    Matrix4x4 scal_matrix = Matrix4x4();

    scal_matrix.at(0, 0) = x;
    scal_matrix.at(1, 1) = y;
    scal_matrix.at(2, 2) = z;

    return scal_matrix;
}

float& Matrix4x4::at(size_t row, size_t col) {
    if(row >= 4 || col >= 4)
        throw std::out_of_range("Matrix index out of range");

    return values[row][col];
}

float Matrix4x4::at(size_t row, size_t col) const {
    if(row >= 4 || col >= 4)
        throw std::out_of_range("Matrix index out of range");

    return values[row][col];
}

Matrix4x4 Matrix4x4::operator*(const Matrix4x4& other) const
{
    Matrix4x4 result;

    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t col = 0; col < 4; ++col) {
            result.values[row][col] = 0.0f;

            for (std::size_t k = 0; k < 4; ++k) {
                result.values[row][col] +=
                    values[row][k] * other.values[k][col];
            }
        }
    }

    return result;
}

Vector4D Matrix4x4::operator*(const Vector4D& vector) const
{
    return Vector4D(
        values[0][0] * vector.x +
        values[0][1] * vector.y +
        values[0][2] * vector.z +
        values[0][3] * vector.w,

        values[1][0] * vector.x +
        values[1][1] * vector.y +
        values[1][2] * vector.z +
        values[1][3] * vector.w,

        values[2][0] * vector.x +
        values[2][1] * vector.y +
        values[2][2] * vector.z +
        values[2][3] * vector.w,

        values[3][0] * vector.x +
        values[3][1] * vector.y +
        values[3][2] * vector.z +
        values[3][3] * vector.w
    );
}

bool Matrix4x4::operator==(const Matrix4x4& other) const
{
    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t col = 0; col < 4; ++col) {
            if (values[row][col] != other.values[row][col]) {
                return false;
            }
        }
    }

    return true;
}
