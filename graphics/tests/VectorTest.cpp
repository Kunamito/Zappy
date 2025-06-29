#include <gtest/gtest.h>

#include <cmath>

#include "utils/Vector.hpp"

class VectorTests : public testing::Test {
   protected:
    VectorTests() {
    }
    ~VectorTests() override {
    }
    void SetUp() override {
    }
    void TearDown() override {
    }
};

TEST_F(VectorTests, length) {
    Math::Vector3D v(1, 1, 1);
    ASSERT_FLOAT_EQ(v.length(), std::sqrt(3.0));

    Math::Vector3D v2(3, 4, 0);
    ASSERT_FLOAT_EQ(v2.length(), 5.0);

    Math::Vector3D v3(0, 0, 0);
    ASSERT_FLOAT_EQ(v3.length(), 0.0);
}

TEST_F(VectorTests, lengthSquared) {
    Math::Vector3D v(1, 1, 1);
    ASSERT_FLOAT_EQ(v.lengthSquared(), 3.0);

    Math::Vector3D v2(3, 4, 0);
    ASSERT_FLOAT_EQ(v2.lengthSquared(), 25.0);

    Math::Vector3D v3(0, 0, 0);
    ASSERT_FLOAT_EQ(v3.lengthSquared(), 0.0);
}

TEST_F(VectorTests, dot) {
    Math::Vector3D v(1, 1, 1);
    Math::Vector3D v2(4, 6, 1);
    ASSERT_EQ(v.dot(v2), 11);

    Math::Vector3D v3(1, 0, 0);
    Math::Vector3D v4(0, 1, 0);
    ASSERT_EQ(v3.dot(v4), 0);

    Math::Vector3D v5(2, 3, 4);
    ASSERT_EQ(v5.dot(v5), v5.lengthSquared());
}

TEST_F(VectorTests, cross) {
    Math::Vector3D v(1, 1, 1);
    Math::Vector3D v2(4, 6, 1);
    Math::Vector3D result = v.cross(v2);
    ASSERT_FLOAT_EQ(result.x, -5);
    ASSERT_FLOAT_EQ(result.y, 3);
    ASSERT_FLOAT_EQ(result.z, 2);

    Math::Vector3D v3(1, 2, 3);
    Math::Vector3D v4(2, 4, 6);
    Math::Vector3D zero_result = v3.cross(v4);
    ASSERT_FLOAT_EQ(zero_result.x, 0);
    ASSERT_FLOAT_EQ(zero_result.y, 0);
    ASSERT_FLOAT_EQ(zero_result.z, 0);

    Math::Vector3D i(1, 0, 0);
    Math::Vector3D j(0, 1, 0);
    Math::Vector3D k = i.cross(j);
    ASSERT_FLOAT_EQ(k.x, 0);
    ASSERT_FLOAT_EQ(k.y, 0);
    ASSERT_FLOAT_EQ(k.z, 1);
}

TEST_F(VectorTests, normalize) {
    Math::Vector3D v(3, 4, 0);
    v.normalize();
    ASSERT_FLOAT_EQ(v.length(), 1.0);
    ASSERT_FLOAT_EQ(v.x, 0.6);
    ASSERT_FLOAT_EQ(v.y, 0.8);
    ASSERT_FLOAT_EQ(v.z, 0.0);
}

TEST_F(VectorTests, normalized) {
    Math::Vector3D v(3, 4, 0);
    Math::Vector3D normalized = v.normalized();
    ASSERT_FLOAT_EQ(normalized.length(), 1.0);
    ASSERT_FLOAT_EQ(normalized.x, 0.6);
    ASSERT_FLOAT_EQ(normalized.y, 0.8);
    ASSERT_FLOAT_EQ(normalized.z, 0.0);

    ASSERT_FLOAT_EQ(v.x, 3);
    ASSERT_FLOAT_EQ(v.y, 4);
    ASSERT_FLOAT_EQ(v.z, 0);
}

TEST_F(VectorTests, rotateX) {
    Math::Vector3D v(1, 1, 0);
    v.rotateX(M_PI / 2);  // 90 degrees
    ASSERT_FLOAT_EQ(v.x, 1);
    ASSERT_NEAR(v.y, 0, 1e-6);
    ASSERT_FLOAT_EQ(v.z, 1);
}

TEST_F(VectorTests, rotatedX) {
    Math::Vector3D v(1, 1, 0);
    Math::Vector3D rotated = v.rotatedX(M_PI / 2);
    ASSERT_FLOAT_EQ(rotated.x, 1);
    ASSERT_NEAR(rotated.y, 0, 1e-6);
    ASSERT_FLOAT_EQ(rotated.z, 1);

    ASSERT_FLOAT_EQ(v.x, 1);
    ASSERT_FLOAT_EQ(v.y, 1);
    ASSERT_FLOAT_EQ(v.z, 0);
}

TEST_F(VectorTests, rotateY) {
    Math::Vector3D v(1, 1, 0);
    v.rotateY(M_PI / 2);  // 90 degrees
    ASSERT_NEAR(v.x, 0, 1e-6);
    ASSERT_FLOAT_EQ(v.y, 1);
    ASSERT_FLOAT_EQ(v.z, -1);
}

TEST_F(VectorTests, rotatedY) {
    Math::Vector3D v(1, 1, 0);
    Math::Vector3D rotated = v.rotatedY(M_PI / 2);
    ASSERT_NEAR(rotated.x, 0, 1e-6);
    ASSERT_FLOAT_EQ(rotated.y, 1);
    ASSERT_FLOAT_EQ(rotated.z, -1);
}

TEST_F(VectorTests, rotateZ) {
    Math::Vector3D v(1, 0, 1);
    v.rotateZ(M_PI / 2);  // 90 degrees
    ASSERT_NEAR(v.x, 0, 1e-6);
    ASSERT_FLOAT_EQ(v.y, 1);
    ASSERT_FLOAT_EQ(v.z, 1);
}

TEST_F(VectorTests, rotatedZ) {
    Math::Vector3D v(1, 0, 1);
    Math::Vector3D rotated = v.rotatedZ(M_PI / 2);
    ASSERT_NEAR(rotated.x, 0, 1e-6);
    ASSERT_FLOAT_EQ(rotated.y, 1);
    ASSERT_FLOAT_EQ(rotated.z, 1);
}

TEST_F(VectorTests, unaryMinus) {
    Math::Vector3D v(1, -2, 3);
    Math::Vector3D negated = -v;
    ASSERT_FLOAT_EQ(negated.x, -1);
    ASSERT_FLOAT_EQ(negated.y, 2);
    ASSERT_FLOAT_EQ(negated.z, -3);
}

TEST_F(VectorTests, vectorAddition) {
    Math::Vector3D v1(1, 2, 3);
    Math::Vector3D v2(4, 5, 6);
    Math::Vector3D result = v1 + v2;
    ASSERT_FLOAT_EQ(result.x, 5);
    ASSERT_FLOAT_EQ(result.y, 7);
    ASSERT_FLOAT_EQ(result.z, 9);
}

TEST_F(VectorTests, vectorSubtraction) {
    Math::Vector3D v1(4, 5, 6);
    Math::Vector3D v2(1, 2, 3);
    Math::Vector3D result = v1 - v2;
    ASSERT_FLOAT_EQ(result.x, 3);
    ASSERT_FLOAT_EQ(result.y, 3);
    ASSERT_FLOAT_EQ(result.z, 3);
}

TEST_F(VectorTests, vectorMultiplication) {
    Math::Vector3D v1(2, 3, 4);
    Math::Vector3D v2(1, 2, 3);
    Math::Vector3D result = v1 * v2;
    ASSERT_FLOAT_EQ(result.x, 2);
    ASSERT_FLOAT_EQ(result.y, 6);
    ASSERT_FLOAT_EQ(result.z, 12);
}

TEST_F(VectorTests, vectorDivision) {
    Math::Vector3D v1(6, 8, 12);
    Math::Vector3D v2(2, 4, 3);
    Math::Vector3D result = v1 / v2;
    ASSERT_FLOAT_EQ(result.x, 3);
    ASSERT_FLOAT_EQ(result.y, 2);
    ASSERT_FLOAT_EQ(result.z, 4);
}

// Vector compound assignment operators
TEST_F(VectorTests, vectorAdditionAssignment) {
    Math::Vector3D v1(1, 2, 3);
    Math::Vector3D v2(4, 5, 6);
    v1 += v2;
    ASSERT_FLOAT_EQ(v1.x, 5);
    ASSERT_FLOAT_EQ(v1.y, 7);
    ASSERT_FLOAT_EQ(v1.z, 9);
}

TEST_F(VectorTests, vectorSubtractionAssignment) {
    Math::Vector3D v1(4, 5, 6);
    Math::Vector3D v2(1, 2, 3);
    v1 -= v2;
    ASSERT_FLOAT_EQ(v1.x, 3);
    ASSERT_FLOAT_EQ(v1.y, 3);
    ASSERT_FLOAT_EQ(v1.z, 3);
}

TEST_F(VectorTests, vectorMultiplicationAssignment) {
    Math::Vector3D v1(2, 3, 4);
    Math::Vector3D v2(1, 2, 3);
    v1 *= v2;
    ASSERT_FLOAT_EQ(v1.x, 2);
    ASSERT_FLOAT_EQ(v1.y, 6);
    ASSERT_FLOAT_EQ(v1.z, 12);
}

TEST_F(VectorTests, vectorDivisionAssignment) {
    Math::Vector3D v1(6, 8, 12);
    Math::Vector3D v2(2, 4, 3);
    v1 /= v2;
    ASSERT_FLOAT_EQ(v1.x, 3);
    ASSERT_FLOAT_EQ(v1.y, 2);
    ASSERT_FLOAT_EQ(v1.z, 4);
}

// Scalar arithmetic operators
TEST_F(VectorTests, scalarAddition) {
    Math::Vector3D v(1, 2, 3);
    Math::Vector3D result = v + 5;
    ASSERT_FLOAT_EQ(result.x, 6);
    ASSERT_FLOAT_EQ(result.y, 7);
    ASSERT_FLOAT_EQ(result.z, 8);
}

TEST_F(VectorTests, scalarSubtraction) {
    Math::Vector3D v(5, 6, 7);
    Math::Vector3D result = v - 2;
    ASSERT_FLOAT_EQ(result.x, 3);
    ASSERT_FLOAT_EQ(result.y, 4);
    ASSERT_FLOAT_EQ(result.z, 5);
}

TEST_F(VectorTests, scalarMultiplication) {
    Math::Vector3D v(1, 2, 3);
    Math::Vector3D result = v * 3;
    ASSERT_FLOAT_EQ(result.x, 3);
    ASSERT_FLOAT_EQ(result.y, 6);
    ASSERT_FLOAT_EQ(result.z, 9);
}

TEST_F(VectorTests, scalarDivision) {
    Math::Vector3D v(6, 8, 12);
    Math::Vector3D result = v / 2;
    ASSERT_FLOAT_EQ(result.x, 3);
    ASSERT_FLOAT_EQ(result.y, 4);
    ASSERT_FLOAT_EQ(result.z, 6);
}

TEST_F(VectorTests, scalarAdditionAssignment) {
    Math::Vector3D v(1, 2, 3);
    v += 5;
    ASSERT_FLOAT_EQ(v.x, 6);
    ASSERT_FLOAT_EQ(v.y, 7);
    ASSERT_FLOAT_EQ(v.z, 8);
}

TEST_F(VectorTests, scalarSubtractionAssignment) {
    Math::Vector3D v(5, 6, 7);
    v -= 2;
    ASSERT_FLOAT_EQ(v.x, 3);
    ASSERT_FLOAT_EQ(v.y, 4);
    ASSERT_FLOAT_EQ(v.z, 5);
}

TEST_F(VectorTests, scalarMultiplicationAssignment) {
    Math::Vector3D v(1, 2, 3);
    v *= 3;
    ASSERT_FLOAT_EQ(v.x, 3);
    ASSERT_FLOAT_EQ(v.y, 6);
    ASSERT_FLOAT_EQ(v.z, 9);
}

TEST_F(VectorTests, scalarDivisionAssignment) {
    Math::Vector3D v(6, 8, 12);
    v /= 2;
    ASSERT_FLOAT_EQ(v.x, 3);
    ASSERT_FLOAT_EQ(v.y, 4);
    ASSERT_FLOAT_EQ(v.z, 6);
}

// Comparison operators
TEST_F(VectorTests, equality) {
    Math::Vector3D v1(1, 2, 3);
    Math::Vector3D v2(1, 2, 3);
    Math::Vector3D v3(1, 2, 4);

    ASSERT_TRUE(v1 == v2);
    ASSERT_FALSE(v1 == v3);
}

TEST_F(VectorTests, lessThan) {
    Math::Vector3D v1(1, 0, 0);
    Math::Vector3D v2(2, 0, 0);
    Math::Vector3D v3(1, 1, 1);

    ASSERT_TRUE(v1 < v2);
    ASSERT_TRUE(v1 < v3);
    ASSERT_FALSE(v2 < v1);
}

TEST_F(VectorTests, nearZero) {
    Math::Vector3D v1(0, 0, 0);
    Math::Vector3D v2(1e-9, 1e-9, 1e-9);
    Math::Vector3D v3(1e-7, 0, 0);

    ASSERT_TRUE(v1.near_zero());
    ASSERT_TRUE(v2.near_zero());
    ASSERT_FALSE(v3.near_zero());
}

TEST_F(VectorTests, setRange) {
    Math::Vector3D v(10, 20, 30);
    v.setRange(100, 50);
    ASSERT_FLOAT_EQ(v.x, 5);
    ASSERT_FLOAT_EQ(v.y, 10);
    ASSERT_FLOAT_EQ(v.z, 15);
}

TEST_F(VectorTests, getAxis) {
    Math::Vector3D v(1, 2, 3);
    ASSERT_FLOAT_EQ(v.getAxis(0), 1);
    ASSERT_FLOAT_EQ(v.getAxis(1), 2);
    ASSERT_FLOAT_EQ(v.getAxis(2), 3);
    ASSERT_FLOAT_EQ(v.getAxis(99), 3);
}

TEST_F(VectorTests, clamp) {
    Math::Vector3D v(5, -2, 10);
    v.clamp(0, 8);
    ASSERT_FLOAT_EQ(v.x, 5);
    ASSERT_FLOAT_EQ(v.y, 0);
    ASSERT_FLOAT_EQ(v.z, 8);
}

TEST_F(VectorTests, clamped) {
    Math::Vector3D v(5, -2, 10);
    Math::Vector3D& result = v.clamped(0, 8);
    ASSERT_FLOAT_EQ(v.x, 5);
    ASSERT_FLOAT_EQ(v.y, 0);
    ASSERT_FLOAT_EQ(v.z, 8);
    ASSERT_EQ(&result, &v);
}

TEST_F(VectorTests, radiusAngle2D) {
    Math::Vector3D v1(1, 0, 0);
    Math::Vector3D v2(0, 1, 0);
    Math::Vector3D v3(-1, 0, 0);
    Math::Vector3D v4(0, -1, 0);

    ASSERT_FLOAT_EQ(v1.radiusAngle2D(), 0);
    ASSERT_FLOAT_EQ(v2.radiusAngle2D(), M_PI / 2);
    ASSERT_FLOAT_EQ(v3.radiusAngle2D(), M_PI);
    ASSERT_FLOAT_EQ(v4.radiusAngle2D(), -M_PI / 2);
}

TEST_F(VectorTests, degreeAngle2D) {
    Math::Vector3D v1(1, 0, 0);
    Math::Vector3D v2(0, 1, 0);
    Math::Vector3D v3(-1, 0, 0);

    ASSERT_FLOAT_EQ(v1.degreeAngle2D(), 0);
    ASSERT_FLOAT_EQ(v2.degreeAngle2D(), 90);
    ASSERT_FLOAT_EQ(v3.degreeAngle2D(), 180);
}
