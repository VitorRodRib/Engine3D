#ifndef VECTOR4D_H
#define VECTOR4D_H

class Vector4D {
public:
    float x;
    float y;
    float z;
    float w;
    
    Vector4D();
    Vector4D(float x, float y, float z, float w = 0.0f);

    Vector4D operator +(const Vector4D &other) const;
    Vector4D operator -(const Vector4D &other) const;
    Vector4D operator *(float scalar) const;
    Vector4D& operator +=(const Vector4D &other);
    bool operator ==(const Vector4D &other) const;

    float dot(const Vector4D &other) const;
    Vector4D cross(const Vector4D &other) const;

    float length() const;
    Vector4D normalized() const;
};

#endif