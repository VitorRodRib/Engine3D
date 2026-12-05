#ifndef MESH_HPP
#define MESH_HPP

#include "Vector4D.hpp"
#include <cstddef>
#include <vector>
#include <cstdint>
#include <string>

typedef struct {
    uint32_t indices[3];
} Triangle;

class Mesh {
public:
    void addVertex(const Vector4D& vertex);
    void addTriangle(uint32_t a, uint32_t b, uint32_t c);

    void addVertices(const std::initializer_list<Vector4D> newVertices);
    void addTriangles(const std::initializer_list<Triangle> newTriangles);

    void clear();

    size_t getVertexCount() const;
    size_t getTriangleCount() const;

    const Vector4D& getVertex(size_t index) const;
    const Triangle& getTriangle(size_t index) const;

    const std::vector<Vector4D>& getVertices() const;
    const std::vector<Triangle>& getTriangles() const;

    bool loadFromOBJ(const std::string& filepath);

    // Calcula o fator de normalização para o tamanho
    // das unidades de dimensão (targetSize)
    float getNormalizationFactor(float targetSize = 2.0f);

private:
    std::vector<Vector4D> vertices;
    std::vector<Triangle> triangles;
};

#endif