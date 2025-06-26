#include <gtest/gtest.h>

#include "CircularBuffer.hpp"

class CircularBufferTests : public testing::Test {
   protected:
    CircularBufferTests() {
    }

    ~CircularBufferTests() override {
    }

    void SetUp() override {
    }

    void TearDown() override {
    }
};

TEST_F(CircularBufferTests, OversizedBuffer) {
    CircularBuffer b(5);

    b.push("test");
    ASSERT_STREQ(b.pop().c_str(), "test");
    b.push("test1");
    ASSERT_STREQ(b.pop().c_str(), "test1");
    b.push("test2");
    ASSERT_STREQ(b.pop().c_str(), "test2");
    b.push("test3");
    ASSERT_STREQ(b.pop().c_str(), "test3");
    b.push("test4");
    ASSERT_STREQ(b.pop().c_str(), "test4");
    b.push("test5");
    ASSERT_STREQ(b.pop().c_str(), "test5");
    b.push("test6");
    ASSERT_STREQ(b.pop().c_str(), "test6");
}

TEST_F(CircularBufferTests, NormalBuffer) {
    CircularBuffer b(5);

    b.push("test");
    ASSERT_STREQ(b.pop().c_str(), "test");
    b.push("test1");
    ASSERT_STREQ(b.pop().c_str(), "test1");
    b.push("test2");
    ASSERT_STREQ(b.pop().c_str(), "test2");
    b.push("test3");
    ASSERT_STREQ(b.pop().c_str(), "test3");
}

TEST_F(CircularBufferTests, EmptyBuffer) {
    CircularBuffer b(10);

    ASSERT_STREQ(b.pop().c_str(), "");
}

TEST_F(CircularBufferTests, Iterators) {
    CircularBuffer b(10);
    int o = 0;

    b.push("test");
    b.push("test");
    b.push("test");
    b.push("test");

    for (auto i : b) {
        o += 1;
        ASSERT_STREQ(i.c_str(), "test");
    }
    ASSERT_EQ(o, 4);
}
