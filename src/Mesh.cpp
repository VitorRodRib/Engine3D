#include "Mesh.hpp"
#include <stdexcept>

void Mesh::addVertex(const Vector4D &vertex) {
    vertices.push_back(vertex);
}

void Mesh::addTriangle(uint32_t a, uint32_t b, uint32_t c) {
    if (a >= vertices.size() ||
        b >= vertices.size() ||
        c >= vertices.size()) {
        throw std::out_of_range("Triangle index out of range");
    }

    triangles.push_back({a, b, c});
}

void Mesh::addVertices(const std::initializer_list<Vector4D> newVertices) {
    vertices.insert(
        vertices.end(),
        newVertices.begin(),
        newVertices.end()
    );
}

void Mesh::addTriangles(const std::initializer_list<Triangle> newTriangles) {
    for (const Triangle& triangle : newTriangles) {
        if (triangle.indices[0] >= vertices.size() ||
            triangle.indices[1] >= vertices.size() ||
            triangle.indices[2] >= vertices.size()) {
            throw std::out_of_range(
                "Triangle index out of range"
            );
        }
    }
    
    triangles.insert(
        triangles.end(),
        newTriangles.begin(),
        newTriangles.end()
    );
}

void Mesh::clear() {
    vertices.clear();
    triangles.clear();
}

size_t Mesh::getVertexCount() const {
    return vertices.size();
}

size_t Mesh::getTriangleCount() const {
    return triangles.size();
}

const Vector4D& Mesh::getVertex(size_t index) const {
    if(index >= vertices.size())
        throw std::out_of_range("Vertex index out of range");

    return vertices[index];
}

const Triangle& Mesh::getTriangle(size_t index) const {
    if(index >= triangles.size())
        throw std::out_of_range("Triangle index out of range");
    
    return triangles[index];
}

const std::vector<Vector4D>& Mesh::getVertices() const {
    return vertices;
}


const std::vector<Triangle>& Mesh::getTriangles() const {
    return triangles;
}


