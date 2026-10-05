#include "Vector4D.hpp"
#include <cmath>
#include <iostream>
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

void testAddition()
{
    Vector4D a(1, 2, 3, 1);
    Vector4D b(5, 6, 7, 0);

    Vector4D result = a + b;

    expect(
        vectorEqual(result, Vector4D(6, 8, 10, 1)),
        "operator+"
    );
}

void testSubtraction()
{
    Vector4D a(5, 7, 9, 1);
    Vector4D b(1, 2, 3, 0);

    Vector4D result = a - b;

    expect(
        vectorEqual(result, Vector4D(4, 5, 6, 1)),
        "operator-"
    );
}

void testScalarMultiplication()
{
    Vector4D v(1, 2, 3, 0);

    Vector4D result = v * 2.0f;

    expect(
        vectorEqual(result, Vector4D(2, 4, 6, 0)),
        "operator*"
    );
}

void testAdditionAssignment()
{
    Vector4D a(1, 2, 3, 1);
    Vector4D b(5, 6, 7, 0);

    a += b;

    expect(
        vectorEqual(a, Vector4D(6, 8, 10, 1)),
        "operator+="
    );
}

void testEquality()
{
    Vector4D a(1, 2, 3, 1);
    Vector4D b(1, 2, 3, 1);
    Vector4D c(1, 2, 3, 0);

    expect(
        a == b,
        "operator== equal vectors"
    );

    expect(
        !(a == c),
        "operator== different w"
    );
}

void testDot()
{
    Vector4D a(1, 2, 3, 1);
    Vector4D b(5, 6, 7, 0);

    float result = a.dot(b);

    // 1*5 + 2*6 + 3*7 + 1*0 = 38
    expect(
        almostEqual(result, 38.0f),
        "dot product"
    );
}

void testCross()
{
    Vector4D a(1, 0, 0, 1);
    Vector4D b(0, 1, 0, 1);

    Vector4D result = a.cross(b);

    expect(
        vectorEqual(result, Vector4D(0, 0, 1, 0)),
        "cross product"
    );
}

void testLength()
{
    Vector4D v(3, 4, 0, 123);

    float result = v.length();

    // sqrt(3² + 4²) = 5
    // w deve ser ignorado.
    expect(
        almostEqual(result, 5.0f),
        "length ignores w"
    );
}

void testNormalized()
{
    Vector4D v(3, 4, 0, 0);

    Vector4D result = v.normalized();

    expect(
        vectorEqual(
            result,
            Vector4D(0.6f, 0.8f, 0.0f, 0.0f)
        ),
        "normalized"
    );

    expect(
        almostEqual(result.length(), 1.0f),
        "normalized vector has length 1"
    );
}

} // namespace

int main()
{
    testAddition();
    testSubtraction();
    testScalarMultiplication();
    testAdditionAssignment();
    testEquality();
    testDot();
    testCross();
    testLength();
    testNormalized();

    std::cout << '\n';
    std::cout << "Passed: " << testsPassed << '\n';
    std::cout << "Failed: " << testsFailed << '\n';

    return testsFailed == 0 ? 0 : 1;
}