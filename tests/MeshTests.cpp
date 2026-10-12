#include "Mesh.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

int testsPassed = 0;
int testsFailed = 0;

void expect(bool condition, const std::string& testName)
{
    if (condition) {
        std::cout << "[PASS] " << testName << '\n';
        ++testsPassed;
    } else {
        std::cout << "[FAIL] " << testName << '\n';
        ++testsFailed;
    }
}

bool almostEqual(float a, float b, float epsilon = 1e-5f)
{
    return std::fabs(a - b) < epsilon;
}

bool vectorEqual(const Vector4D& a, const Vector4D& b)
{
    return almostEqual(a.x, b.x) &&
           almostEqual(a.y, b.y) &&
           almostEqual(a.z, b.z) &&
           almostEqual(a.w, b.w);
}

bool triangleEqual(
    const Triangle& a,
    const Triangle& b
)
{
    return a.indices[0] == b.indices[0] &&
           a.indices[1] == b.indices[1] &&
           a.indices[2] == b.indices[2];
}

void testAddVertex()
{
    Mesh mesh;

    Vector4D vertex(1, 2, 3, 1);

    mesh.addVertex(vertex);

    expect(
        mesh.getVertexCount() == 1,
        "addVertex increases vertex count"
    );

    expect(
        vectorEqual(mesh.getVertex(0), vertex),
        "addVertex stores vertex"
    );
}

void testAddVertices()
{
    Mesh mesh;

    mesh.addVertices({
        Vector4D(0, 0, 0, 1),
        Vector4D(1, 0, 0, 1),
        Vector4D(0, 1, 0, 1)
    });

    expect(
        mesh.getVertexCount() == 3,
        "addVertices adds multiple vertices"
    );

    expect(
        vectorEqual(
            mesh.getVertex(0),
            Vector4D(0, 0, 0, 1)
        ),
        "addVertices stores first vertex"
    );

    expect(
        vectorEqual(
            mesh.getVertex(1),
            Vector4D(1, 0, 0, 1)
        ),
        "addVertices stores second vertex"
    );

    expect(
        vectorEqual(
            mesh.getVertex(2),
            Vector4D(0, 1, 0, 1)
        ),
        "addVertices stores third vertex"
    );
}

void testAddTriangle()
{
    Mesh mesh;

    mesh.addVertices({
        Vector4D(0, 0, 0, 1),
        Vector4D(1, 0, 0, 1),
        Vector4D(0, 1, 0, 1)
    });

    mesh.addTriangle(0, 1, 2);

    expect(
        mesh.getTriangleCount() == 1,
        "addTriangle increases triangle count"
    );

    Triangle expected = {{0, 1, 2}};

    expect(
        triangleEqual(mesh.getTriangle(0), expected),
        "addTriangle stores vertex indices"
    );
}

void testAddTriangles()
{
    Mesh mesh;

    mesh.addVertices({
        Vector4D(0, 0, 0, 1),
        Vector4D(1, 0, 0, 1),
        Vector4D(1, 1, 0, 1),
        Vector4D(0, 1, 0, 1)
    });

    mesh.addTriangles({
        {{0, 1, 2}},
        {{0, 2, 3}}
    });

    expect(
        mesh.getTriangleCount() == 2,
        "addTriangles adds multiple triangles"
    );

    expect(
        triangleEqual(
            mesh.getTriangle(0),
            Triangle{{0, 1, 2}}
        ),
        "addTriangles stores first triangle"
    );

    expect(
        triangleEqual(
            mesh.getTriangle(1),
            Triangle{{0, 2, 3}}
        ),
        "addTriangles stores second triangle"
    );
}

void testInvalidTriangle()
{
    Mesh mesh;

    mesh.addVertices({
        Vector4D(0, 0, 0, 1),
        Vector4D(1, 0, 0, 1),
        Vector4D(0, 1, 0, 1)
    });

    bool exceptionThrown = false;

    try {
        mesh.addTriangle(0, 1, 3);
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    expect(
        exceptionThrown,
        "addTriangle throws for invalid index"
    );

    expect(
        mesh.getTriangleCount() == 0,
        "invalid triangle is not added"
    );
}

void testInvalidTriangles()
{
    Mesh mesh;

    mesh.addVertices({
        Vector4D(0, 0, 0, 1),
        Vector4D(1, 0, 0, 1),
        Vector4D(0, 1, 0, 1)
    });

    bool exceptionThrown = false;

    try {
        mesh.addTriangles({
            {{0, 1, 2}},
            {{0, 2, 3}}
        });
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    expect(
        exceptionThrown,
        "addTriangles throws for invalid index"
    );

    expect(
        mesh.getTriangleCount() == 0,
        "invalid triangles are not added"
    );
}

void testGetInvalidVertex()
{
    Mesh mesh;

    mesh.addVertex(Vector4D(1, 2, 3, 1));

    bool exceptionThrown = false;

    try {
        mesh.getVertex(1);
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    expect(
        exceptionThrown,
        "getVertex throws for invalid index"
    );
}

void testGetInvalidTriangle()
{
    Mesh mesh;

    mesh.addVertices({
        Vector4D(0, 0, 0, 1),
        Vector4D(1, 0, 0, 1),
        Vector4D(0, 1, 0, 1)
    });

    mesh.addTriangle(0, 1, 2);

    bool exceptionThrown = false;

    try {
        mesh.getTriangle(1);
    }
    catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    expect(
        exceptionThrown,
        "getTriangle throws for invalid index"
    );
}

void testGetVertices()
{
    Mesh mesh;

    mesh.addVertices({
        Vector4D(1, 2, 3, 1),
        Vector4D(4, 5, 6, 1)
    });

    const std::vector<Vector4D>& vertices = mesh.getVertices();

    expect(
        vertices.size() == 2,
        "getVertices returns all vertices"
    );

    expect(
        vectorEqual(
            vertices[0],
            Vector4D(1, 2, 3, 1)
        ),
        "getVertices returns correct data"
    );
}

void testGetTriangles()
{
    Mesh mesh;

    mesh.addVertices({
        Vector4D(0, 0, 0, 1),
        Vector4D(1, 0, 0, 1),
        Vector4D(0, 1, 0, 1)
    });

    mesh.addTriangle(0, 1, 2);

    const std::vector<Triangle>& triangles =
        mesh.getTriangles();

    expect(
        triangles.size() == 1,
        "getTriangles returns all triangles"
    );

    expect(
        triangleEqual(
            triangles[0],
            Triangle{{0, 1, 2}}
        ),
        "getTriangles returns correct data"
    );
}

void testClear()
{
    Mesh mesh;

    mesh.addVertices({
        Vector4D(0, 0, 0, 1),
        Vector4D(1, 0, 0, 1),
        Vector4D(0, 1, 0, 1)
    });

    mesh.addTriangle(0, 1, 2);

    mesh.clear();

    expect(
        mesh.getVertexCount() == 0,
        "clear removes all vertices"
    );

    expect(
        mesh.getTriangleCount() == 0,
        "clear removes all triangles"
    );
}

} // namespace

int main()
{
    testAddVertex();
    testAddVertices();

    testAddTriangle();
    testAddTriangles();

    testInvalidTriangle();
    testInvalidTriangles();

    testGetInvalidVertex();
    testGetInvalidTriangle();

    testGetVertices();
    testGetTriangles();

    testClear();

    std::cout << '\n';
    std::cout << "Passed: " << testsPassed << '\n';
    std::cout << "Failed: " << testsFailed << '\n';

    return testsFailed == 0 ? 0 : 1;
}