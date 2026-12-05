#include "Mesh.hpp"
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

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

bool Mesh::loadFromOBJ(const std::string& filepath) {
    std::ifstream file(filepath);

    if(!file.is_open())
        return false;

    std::vector<Vector4D> loadedVertices;
    std::vector<Triangle> loadedTriangles;

    std::string line;

    while(std::getline(file, line)) {
        std::istringstream stream(line);
        std::string type;

        if(!(stream >> type) || type[0] == '#')
            continue;

        if(type == "v") {
            float x, y, z;

            if(!(stream >> x >> y >> z))
                return false;

            loadedVertices.emplace_back(x, y, z, 1.0f);
        }
        else if(type == "f") {
            std::vector<uint32_t> faceIndices; // Triangle usa uint_32 para os indices
            std::string token;
            int index;
            int resolvedIndex;

            while(stream >> token) {
                // f 1 2 3
                const size_t slashPos = token.find('/');
                const std::string substrVertex = token.substr(0, slashPos);

                if(substrVertex.empty())
                    return false;

                try {
                    size_t parsedChars = 0;
                    index = std::stoi(substrVertex, &parsedChars);

                    if(parsedChars != substrVertex.size())
                        return false;
                } catch(...) {
                    return false;
                }

                if(index == 0) {
                    return false;
                }
                else if(index > 0) {
                    resolvedIndex = index - 1;
                }
                else {
                    resolvedIndex = loadedVertices.size() + index;
                }

                if(resolvedIndex < 0 || resolvedIndex >= loadedVertices.size())
                    return false;
                    
                faceIndices.push_back(static_cast<uint32_t>(resolvedIndex));
            }

            if(faceIndices.size() < 3)
                return false;

            for(size_t i = 1; i + 1 < faceIndices.size(); ++i) {
                loadedTriangles.push_back({
                        faceIndices[0],
                        faceIndices[i],
                        faceIndices[i+1]
                });
            }
        }
    }

    if(file.bad() || loadedVertices.empty() || loadedTriangles.empty())
        return false;

    vertices  = std::move(loadedVertices);
    triangles = std::move(loadedTriangles);

    return true;
}

// Calcula o fator de normalização para o tamanho
// das unidades de dimensão (targetSize)
float Mesh::getNormalizationFactor(float targetSize) {
    if(vertices.empty())
        return 0.0f;

    float minX = vertices[0].x;
    float minY = vertices[0].y;
    float minZ = vertices[0].z;

    float maxX = vertices[0].x;
    float maxY = vertices[0].y;
    float maxZ = vertices[0].z;

    // Calcula os limites da bounding box
    for (const auto& vertex : vertices) {
        minX = std::min(minX, vertex.x);
        minY = std::min(minY, vertex.y);
        minZ = std::min(minZ, vertex.z);

        maxX = std::max(maxX, vertex.x);
        maxY = std::max(maxY, vertex.y);
        maxZ = std::max(maxZ, vertex.z);
    }

    float sizeX = maxX - minX;
    float sizeY = maxY - minY;
    float sizeZ = maxZ - minZ;

    float maxDimension = std::max({
        sizeX,
        sizeY,
        sizeZ
    });

    if (maxDimension <= 0.0f)
        return 0.0f;

    return targetSize / maxDimension;
}