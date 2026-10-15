#include "Matrix4x4.hpp"

#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

int testsPassed = 0;
int testsFailed = 0;

constexpr float PI = 3.14159265358979323846f;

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

bool matrixEqual(const Matrix4x4& a, const Matrix4x4& b)
{
    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t col = 0; col < 4; ++col) {
            if (!almostEqual(a.at(row, col), b.at(row, col))) {
                return false;
            }
        }
    }

    return true;
}

bool vectorEqual(const Vector4D& a, const Vector4D& b)
{
    return almostEqual(a.x, b.x) &&
           almostEqual(a.y, b.y) &&
           almostEqual(a.z, b.z) &&
           almostEqual(a.w, b.w);
}

void testDefaultConstructor()
{
    Matrix4x4 matrix;
    Matrix4x4 expected;

    expect(
        matrixEqual(matrix, expected),
        "default constructor initializes identity matrix"
    );

    expect(
        almostEqual(matrix.at(0, 0), 1.0f) &&
        almostEqual(matrix.at(1, 1), 1.0f) &&
        almostEqual(matrix.at(2, 2), 1.0f) &&
        almostEqual(matrix.at(3, 3), 1.0f),
        "identity matrix has ones on diagonal"
    );

    expect(
        almostEqual(matrix.at(0, 1), 0.0f) &&
        almostEqual(matrix.at(0, 2), 0.0f) &&
        almostEqual(matrix.at(0, 3), 0.0f) &&
        almostEqual(matrix.at(1, 0), 0.0f) &&
        almostEqual(matrix.at(1, 2), 0.0f) &&
        almostEqual(matrix.at(1, 3), 0.0f) &&
        almostEqual(matrix.at(2, 0), 0.0f) &&
        almostEqual(matrix.at(2, 1), 0.0f) &&
        almostEqual(matrix.at(2, 3), 0.0f) &&
        almostEqual(matrix.at(3, 0), 0.0f) &&
        almostEqual(matrix.at(3, 1), 0.0f) &&
        almostEqual(matrix.at(3, 2), 0.0f),
        "identity matrix has zeros outside diagonal"
    );
}

void testArrayConstructor()
{
    const float values[4][4] = {
        {1,  2,  3,  4},
        {5,  6,  7,  8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    Matrix4x4 matrix(values);

    expect(
        almostEqual(matrix.at(0, 0), 1.0f) &&
        almostEqual(matrix.at(0, 3), 4.0f) &&
        almostEqual(matrix.at(1, 2), 7.0f) &&
        almostEqual(matrix.at(2, 1), 10.0f) &&
        almostEqual(matrix.at(3, 3), 16.0f),
        "array constructor stores values correctly"
    );
}

void testAccessElement()
{
    Matrix4x4 matrix;

    matrix.at(1, 2) = 5.0f;

    expect(
        almostEqual(matrix.at(1, 2), 5.0f),
        "at modifies and retrieves element"
    );
}

void testInvalidAccess()
{
    Matrix4x4 matrix;

    bool rowException = false;
    bool colException = false;

    try {
        matrix.at(4, 0);
    }
    catch (const std::out_of_range&) {
        rowException = true;
    }

    try {
        matrix.at(0, 4);
    }
    catch (const std::out_of_range&) {
        colException = true;
    }

    expect(rowException, "at throws for invalid row");
    expect(colException, "at throws for invalid column");
}

void testIdentity()
{
    Matrix4x4 matrix = Matrix4x4::identity();
    Matrix4x4 expected;

    expect(
        matrixEqual(matrix, expected),
        "identity returns identity matrix"
    );
}

// --------------------------------------------------
// Translation
// --------------------------------------------------

void testTranslation()
{
    Matrix4x4 matrix = Matrix4x4::translation(5.0f, -2.0f, 3.0f);

    const float expectedValues[4][4] = {
        {1, 0, 0,  5},
        {0, 1, 0, -2},
        {0, 0, 1,  3},
        {0, 0, 0,  1}
    };

    Matrix4x4 expected(expectedValues);

    expect(
        matrixEqual(matrix, expected),
        "translation creates correct matrix"
    );
}

void testTranslationOfPoint()
{
    Matrix4x4 translation =
        Matrix4x4::translation(5.0f, 0.0f, -2.0f);

    Vector4D point(2, 3, 1, 1);
    Vector4D result = translation * point;

    expect(
        vectorEqual(result, Vector4D(7, 3, -1, 1)),
        "translation transforms point correctly"
    );
}

void testTranslationOfDirection()
{
    Matrix4x4 translation =
        Matrix4x4::translation(5.0f, 10.0f, -3.0f);

    Vector4D direction(1, 2, 3, 0);
    Vector4D result = translation * direction;

    expect(
        vectorEqual(result, direction),
        "translation does not affect direction with w = 0"
    );
}

// --------------------------------------------------
// Scaling
// --------------------------------------------------

void testScaling()
{
    Matrix4x4 matrix = Matrix4x4::scaling(2.0f, 3.0f, 4.0f);

    const float expectedValues[4][4] = {
        {2, 0, 0, 0},
        {0, 3, 0, 0},
        {0, 0, 4, 0},
        {0, 0, 0, 1}
    };

    Matrix4x4 expected(expectedValues);

    expect(
        matrixEqual(matrix, expected),
        "scaling creates correct matrix"
    );
}

void testScalingOfPoint()
{
    Matrix4x4 scaling = Matrix4x4::scaling(2.0f, 3.0f, 4.0f);

    Vector4D point(1, 2, 3, 1);
    Vector4D result = scaling * point;

    expect(
        vectorEqual(result, Vector4D(2, 6, 12, 1)),
        "scaling transforms point correctly"
    );
}

void testUniformScaling()
{
    Matrix4x4 scaling = Matrix4x4::scaling(2.0f, 2.0f, 2.0f);

    Vector4D point(1, -3, 4, 1);
    Vector4D result = scaling * point;

    expect(
        vectorEqual(result, Vector4D(2, -6, 8, 1)),
        "uniform scaling scales all axes equally"
    );
}

void testZeroScaling()
{
    Matrix4x4 scaling = Matrix4x4::scaling(0.0f, 0.0f, 0.0f);

    Vector4D point(1, 2, 3, 1);
    Vector4D result = scaling * point;

    expect(
        vectorEqual(result, Vector4D(0, 0, 0, 1)),
        "zero scaling collapses point to origin"
    );
}

// --------------------------------------------------
// Rotation X
// --------------------------------------------------

void testRotationX()
{
    Matrix4x4 matrix = Matrix4x4::rotationX(PI / 2.0f);

    const float expectedValues[4][4] = {
        {1,  0,  0, 0},
        {0,  0, -1, 0},
        {0,  1,  0, 0},
        {0,  0,  0, 1}
    };

    Matrix4x4 expected(expectedValues);

    expect(
        matrixEqual(matrix, expected),
        "rotationX creates correct matrix for 90 degrees"
    );
}

void testRotationXOfPoint()
{
    Matrix4x4 rotation = Matrix4x4::rotationX(PI / 2.0f);

    Vector4D point(0, 1, 0, 1);
    Vector4D result = rotation * point;

    expect(
        vectorEqual(result, Vector4D(0, 0, 1, 1)),
        "rotationX transforms point correctly"
    );
}

// --------------------------------------------------
// Rotation Y
// --------------------------------------------------

void testRotationY()
{
    Matrix4x4 matrix = Matrix4x4::rotationY(PI / 2.0f);

    const float expectedValues[4][4] = {
        { 0, 0, 1, 0},
        { 0, 1, 0, 0},
        {-1, 0, 0, 0},
        { 0, 0, 0, 1}
    };

    Matrix4x4 expected(expectedValues);

    expect(
        matrixEqual(matrix, expected),
        "rotationY creates correct matrix for 90 degrees"
    );
}

void testRotationYOfPoint()
{
    Matrix4x4 rotation = Matrix4x4::rotationY(PI / 2.0f);

    Vector4D point(0, 0, 1, 1);
    Vector4D result = rotation * point;

    expect(
        vectorEqual(result, Vector4D(1, 0, 0, 1)),
        "rotationY transforms point correctly"
    );
}

// --------------------------------------------------
// Rotation Z
// --------------------------------------------------

void testRotationZ()
{
    Matrix4x4 matrix = Matrix4x4::rotationZ(PI / 2.0f);

    const float expectedValues[4][4] = {
        {0, -1, 0, 0},
        {1,  0, 0, 0},
        {0,  0, 1, 0},
        {0,  0, 0, 1}
    };

    Matrix4x4 expected(expectedValues);

    expect(
        matrixEqual(matrix, expected),
        "rotationZ creates correct matrix for 90 degrees"
    );
}

void testRotationZOfPoint()
{
    Matrix4x4 rotation = Matrix4x4::rotationZ(PI / 2.0f);

    Vector4D point(1, 0, 0, 1);
    Vector4D result = rotation * point;

    expect(
        vectorEqual(result, Vector4D(0, 1, 0, 1)),
        "rotationZ transforms point correctly"
    );
}

// --------------------------------------------------
// Matrix multiplication
// --------------------------------------------------

void testMatrixMultiplication()
{
    const float valuesA[4][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    const float valuesB[4][4] = {
        {1, 0, 0, 0},
        {0, 2, 0, 0},
        {0, 0, 3, 0},
        {0, 0, 0, 4}
    };

    const float expectedValues[4][4] = {
        {1,  4,  9, 16},
        {5, 12, 21, 32},
        {9, 20, 33, 48},
        {13, 28, 45, 64}
    };

    Matrix4x4 a(valuesA);
    Matrix4x4 b(valuesB);
    Matrix4x4 expected(expectedValues);

    Matrix4x4 result = a * b;

    expect(
        matrixEqual(result, expected),
        "operator* multiplies matrices correctly"
    );
}

void testMultiplicationByIdentity()
{
    const float values[4][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    Matrix4x4 matrix(values);
    Matrix4x4 identity;

    expect(
        matrixEqual(matrix * identity, matrix),
        "matrix multiplied by identity remains unchanged"
    );

    expect(
        matrixEqual(identity * matrix, matrix),
        "identity multiplied by matrix remains unchanged"
    );
}

// --------------------------------------------------
// Vector multiplication
// --------------------------------------------------

void testVectorMultiplication()
{
    Matrix4x4 matrix;

    Vector4D vector(2, 3, 4, 1);
    Vector4D result = matrix * vector;

    expect(
        vectorEqual(result, vector),
        "operator* identity matrix preserves vector"
    );
}

void testVectorMultiplicationWithValues()
{
    const float values[4][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    Matrix4x4 matrix(values);

    Vector4D vector(1, 2, 3, 1);
    Vector4D result = matrix * vector;

    // x = 1*1 + 2*2 + 3*3 + 4*1 = 18
    // y = 5*1 + 6*2 + 7*3 + 8*1 = 46
    // z = 9*1 + 10*2 + 11*3 + 12*1 = 74
    // w = 13*1 + 14*2 + 15*3 + 16*1 = 102

    expect(
        vectorEqual(result, Vector4D(18, 46, 74, 102)),
        "operator* multiplies matrix by vector correctly"
    );
}

// --------------------------------------------------
// Equality
// --------------------------------------------------

void testEquality()
{
    const float valuesA[4][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    const float valuesB[4][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    const float valuesC[4][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 17}
    };

    Matrix4x4 a(valuesA);
    Matrix4x4 b(valuesB);
    Matrix4x4 c(valuesC);

    expect(a == b, "operator== equal matrices");
    expect(!(a == c), "operator== different matrices");
}

// --------------------------------------------------
// Combined transformations
// --------------------------------------------------

void testCombinedTransformations()
{
    Matrix4x4 translation = Matrix4x4::translation(5, 0, 0);
    Matrix4x4 rotation = Matrix4x4::rotationZ(PI / 2.0f);
    Matrix4x4 scaling = Matrix4x4::scaling(2, 2, 2);

    // Com vetores-coluna, a escala é aplicada primeiro,
    // depois a rotação e, por último, a translação.
    Matrix4x4 modelMatrix = translation * rotation * scaling;

    Vector4D point(1, 0, 0, 1);
    Vector4D result = modelMatrix * point;

    expect(
        vectorEqual(result, Vector4D(5, 2, 0, 1)),
        "combined scale, rotation and translation"
    );
}

} // namespace

int main()
{
    testDefaultConstructor();
    testArrayConstructor();
    testAccessElement();
    testInvalidAccess();
    testIdentity();

    testTranslation();
    testTranslationOfPoint();
    testTranslationOfDirection();

    testScaling();
    testScalingOfPoint();
    testUniformScaling();
    testZeroScaling();

    testRotationX();
    testRotationXOfPoint();

    testRotationY();
    testRotationYOfPoint();

    testRotationZ();
    testRotationZOfPoint();

    testMatrixMultiplication();
    testMultiplicationByIdentity();

    testVectorMultiplication();
    testVectorMultiplicationWithValues();

    testEquality();

    testCombinedTransformations();

    std::cout << '\n';
    std::cout << "Passed: " << testsPassed << '\n';
    std::cout << "Failed: " << testsFailed << '\n';

    return testsFailed == 0 ? 0 : 1;
}