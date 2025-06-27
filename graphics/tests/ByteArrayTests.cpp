#include <fcntl.h>
#include <gtest/gtest.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>

#include "ByteArray.hpp"

class ByteArrayTests : public testing::Test {
   protected:
    ByteArrayTests() {
    }
    ~ByteArrayTests() override {
    }
    void SetUp() override {
    }
    void TearDown() override {
    }
};

TEST_F(ByteArrayTests, defaultConstructor) {
    ByteArray arr;
    ASSERT_EQ(arr.getSize(), 0);
    ASSERT_EQ(arr.getString(), "");
}

TEST_F(ByteArrayTests, sizeDataConstructor) {
    const char* data = "Hello";
    ByteArray arr(5, data);
    ASSERT_EQ(arr.getSize(), 5);
    ASSERT_EQ(arr.getString(), "Hello");
}

TEST_F(ByteArrayTests, stringConstructor) {
    std::string str = "Test String";
    ByteArray arr(str);
    ASSERT_EQ(arr.getSize(), 11);
    ASSERT_EQ(arr.getString(), "Test String");
}

TEST_F(ByteArrayTests, cStringConstructor) {
    const char* cstr = "C String";
    ByteArray arr(cstr);
    ASSERT_EQ(arr.getSize(), 8);
    ASSERT_EQ(arr.getString(), "C String");
}

TEST_F(ByteArrayTests, templateConstructor) {
    int value = 42;
    ByteArray arr(value);
    ASSERT_EQ(arr.getSize(), sizeof(int));
}

TEST_F(ByteArrayTests, stringAssignmentOperator) {
    ByteArray arr;
    std::string str = "Assigned";
    arr = str;
    ASSERT_EQ(arr.getSize(), 8);
    ASSERT_EQ(arr.getString(), "Assigned");
}

TEST_F(ByteArrayTests, getSizeEmpty) {
    ByteArray arr;
    ASSERT_EQ(arr.getSize(), 0);
}

TEST_F(ByteArrayTests, getSizeNonEmpty) {
    ByteArray arr("Test");
    ASSERT_EQ(arr.getSize(), 4);
}

TEST_F(ByteArrayTests, writeToFdEmpty) {
    ByteArray arr;
    int pipefd[2];
    ASSERT_EQ(pipe(pipefd), 0);

    int result = arr.writeToFd(pipefd[1]);
    ASSERT_EQ(result, 0);

    close(pipefd[0]);
    close(pipefd[1]);
}

TEST_F(ByteArrayTests, writeToFdNonEmpty) {
    ByteArray arr("Hello");
    int pipefd[2];
    ASSERT_EQ(pipe(pipefd), 0);

    int result = arr.writeToFd(pipefd[1]);
    ASSERT_EQ(result, 5);

    char buffer[10];
    read(pipefd[0], buffer, 5);
    buffer[5] = '\0';
    ASSERT_STREQ(buffer, "Hello");

    close(pipefd[0]);
    close(pipefd[1]);
}

TEST_F(ByteArrayTests, writeToFdInvalidFd) {
    ByteArray arr("Test");
    ASSERT_THROW(arr.writeToFd(-1), WriteException);
}

TEST_F(ByteArrayTests, writeToFdPartialWrite) {
    ByteArray arr("Hello World");
    int pipefd[2];
    ASSERT_EQ(pipe(pipefd), 0);

    int result = arr.writeToFd(pipefd[1]);
    ASSERT_GT(result, 0);
    ASSERT_LE(result, 11);

    close(pipefd[0]);
    close(pipefd[1]);
}

TEST_F(ByteArrayTests, toByteStringEmpty) {
    ByteArray arr;
    std::string result = arr.toByteString(0);
    ASSERT_EQ(result, "");
}

TEST_F(ByteArrayTests, toByteStringNonEmpty) {
    ByteArray arr("AB");
    std::string result = arr.toByteString(2);
    ASSERT_EQ(result, " 65  66 ");
}

TEST_F(ByteArrayTests, toByteStringSingleByte) {
    ByteArray arr("A");
    std::string result = arr.toByteString(1);
    ASSERT_EQ(result, " 65 ");
}

TEST_F(ByteArrayTests, getDatatypeInt) {
    int value = 42;
    ByteArray arr(sizeof(int), &value);
    int result = arr.getDatatype<int>();
    ASSERT_EQ(result, 42);
}

TEST_F(ByteArrayTests, getDatatypeFloat) {
    float value = 3.14f;
    ByteArray arr(sizeof(float), &value);
    float result = arr.getDatatype<float>();
    ASSERT_FLOAT_EQ(result, 3.14f);
}

TEST_F(ByteArrayTests, getDatatypeDouble) {
    double value = 2.718;
    ByteArray arr(sizeof(double), &value);
    double result = arr.getDatatype<double>();
    ASSERT_DOUBLE_EQ(result, 2.718);
}

TEST_F(ByteArrayTests, getDatatypeChar) {
    char value = 'X';
    ByteArray arr(sizeof(char), &value);
    char result = arr.getDatatype<char>();
    ASSERT_EQ(result, 'X');
}

TEST_F(ByteArrayTests, getDatatypeInsufficientData) {
    ByteArray arr("Hi");
    ASSERT_THROW(arr.getDatatype<long long>(), DataTypeException);
}

TEST_F(ByteArrayTests, getDatatypeExactSize) {
    int value = 123;
    ByteArray arr(sizeof(int), &value);
    ASSERT_NO_THROW(arr.getDatatype<int>());
}

TEST_F(ByteArrayTests, additionOperatorTemplate) {
    ByteArray arr1("Hello");
    int value = 42;
    ByteArray result = arr1 + value;
    ASSERT_GT(result.getSize(), arr1.getSize());
}

TEST_F(ByteArrayTests, additionOperatorByteArray) {
    ByteArray arr1("Hello");
    ByteArray arr2(" World");
    ByteArray result = arr1 + arr2;
    ASSERT_EQ(result.getSize(), 11);
    ASSERT_EQ(result.getString(), "Hello World");
}

TEST_F(ByteArrayTests, additionOperatorEmpty) {
    ByteArray arr1;
    ByteArray arr2("Test");
    ByteArray result = arr1 + arr2;
    ASSERT_EQ(result.getSize(), 4);
    ASSERT_EQ(result.getString(), "Test");
}

TEST_F(ByteArrayTests, additionOperatorBothEmpty) {
    ByteArray arr1;
    ByteArray arr2;
    ByteArray result = arr1 + arr2;
    ASSERT_EQ(result.getSize(), 0);
    ASSERT_EQ(result.getString(), "");
}

TEST_F(ByteArrayTests, additionAssignmentOperator) {
    ByteArray arr1("Hello");
    ByteArray arr2(" World");
    arr1 += arr2;
    ASSERT_EQ(arr1.getSize(), 11);
    ASSERT_EQ(arr1.getString(), "Hello World");
}

TEST_F(ByteArrayTests, additionAssignmentOperatorEmpty) {
    ByteArray arr1;
    ByteArray arr2("Test");
    arr1 += arr2;
    ASSERT_EQ(arr1.getSize(), 4);
    ASSERT_EQ(arr1.getString(), "Test");
}

TEST_F(ByteArrayTests, additionAssignmentOperatorSelf) {
    ByteArray arr("Hi");
    arr += arr;
    ASSERT_EQ(arr.getSize(), 4);
    ASSERT_EQ(arr.getString(), "HiHi");
}

TEST_F(ByteArrayTests, getStringEmpty) {
    ByteArray arr;
    ASSERT_EQ(arr.getString(), "");
}

TEST_F(ByteArrayTests, getStringNonEmpty) {
    ByteArray arr("Test String");
    ASSERT_EQ(arr.getString(), "Test String");
}

TEST_F(ByteArrayTests, getStringAfterModification) {
    ByteArray arr("Original");
    std::string newValue = "Modified";
    arr = newValue;
    ASSERT_EQ(arr.getString(), "Modified");
}

TEST_F(ByteArrayTests, getCStringNoOffset) {
    ByteArray arr("Hello World");
    const char* result = arr.getcString();
    ASSERT_STREQ(result, "Hello World");
}

TEST_F(ByteArrayTests, getCStringWithOffset) {
    ByteArray arr("Hello World");
    const char* result = arr.getcString(6);
    ASSERT_STREQ(result, "World");
}

TEST_F(ByteArrayTests, getCStringOffsetAtEnd) {
    ByteArray arr("Test");
    const char* result = arr.getcString(4);
    ASSERT_STREQ(result, "");
}

TEST_F(ByteArrayTests, getCStringZeroOffset) {
    ByteArray arr("Test");
    const char* result = arr.getcString(0);
    ASSERT_STREQ(result, "Test");
}

TEST_F(ByteArrayTests, writeExceptionMessage) {
    try {
        throw WriteException("Test error message");
    } catch (const WriteException& e) {
        std::string msg = e.what();
        ASSERT_EQ(msg, "Test error message");
    }
}

TEST_F(ByteArrayTests, dataTypeExceptionMessage) {
    try {
        throw DataTypeException("Type error message");
    } catch (const DataTypeException& e) {
        std::string msg = e.what();
        ASSERT_EQ(msg, "Type error message");
    }
}

TEST_F(ByteArrayTests, writeExceptionInheritance) {
    WriteException we("test");
    std::exception* e = &we;
    ASSERT_NE(e->what(), nullptr);
}

TEST_F(ByteArrayTests, dataTypeExceptionInheritance) {
    DataTypeException dte("test");
    std::exception* e = &dte;
    ASSERT_NE(e->what(), nullptr);
}

TEST_F(ByteArrayTests, binaryDataHandling) {
    unsigned char binaryData[] = {0x00, 0xFF, 0x7F, 0x80, 0x01};
    ByteArray arr(5, binaryData);
    ASSERT_EQ(arr.getSize(), 5);

    unsigned char result = arr.getDatatype<unsigned char>();
    ASSERT_EQ(result, 0x00);
}

TEST_F(ByteArrayTests, largeDataHandling) {
    std::string largeString(1000, 'A');
    ByteArray arr(largeString);
    ASSERT_EQ(arr.getSize(), 1000);
    ASSERT_EQ(arr.getString().length(), 1000);
}

TEST_F(ByteArrayTests, multipleOperations) {
    ByteArray arr1("Part1");
    ByteArray arr2("Part2");
    ByteArray arr3("Part3");

    ByteArray result = arr1 + arr2 + arr3;
    ASSERT_EQ(result.getString(), "Part1Part2Part3");
    ASSERT_EQ(result.getSize(), 15);
}

TEST_F(ByteArrayTests, structDataType) {
    struct TestStruct {
        int a;
        float b;
        char c;
    };

    TestStruct original = {42, 3.14f, 'X'};
    ByteArray arr(sizeof(TestStruct), &original);

    TestStruct result = arr.getDatatype<TestStruct>();
    ASSERT_EQ(result.a, 42);
    ASSERT_FLOAT_EQ(result.b, 3.14f);
    ASSERT_EQ(result.c, 'X');
}
