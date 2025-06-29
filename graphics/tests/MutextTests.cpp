#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <string>
#include <thread>
#include <vector>

#include "MutexEncap.hpp"

class MutexWrapperTests : public testing::Test {
   protected:
    MutexWrapperTests() {
    }
    ~MutexWrapperTests() override {
    }
    void SetUp() override {
    }
    void TearDown() override {
    }
};

TEST_F(MutexWrapperTests, defaultConstructor) {
    MutexWrapper<int> wrapper(0);
    int value = wrapper.getter();
    ASSERT_EQ(value, 0);
}

TEST_F(MutexWrapperTests, getterBasic) {
    MutexWrapper<int> wrapper;
    wrapper.setter(42);
    int result = wrapper.getter();
    ASSERT_EQ(result, 42);
}

TEST_F(MutexWrapperTests, getterString) {
    MutexWrapper<std::string> wrapper;
    std::string testValue = "Hello World";
    wrapper.setter(testValue);
    std::string result = wrapper.getter();
    ASSERT_EQ(result, "Hello World");
}

TEST_F(MutexWrapperTests, getterFloat) {
    MutexWrapper<float> wrapper;
    wrapper.setter(3.14f);
    float result = wrapper.getter();
    ASSERT_FLOAT_EQ(result, 3.14f);
}

TEST_F(MutexWrapperTests, getterTrySuccess) {
    MutexWrapper<int> wrapper;
    wrapper.setter(123);
    auto result = wrapper.getterTry();
    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value(), 123);
}

TEST_F(MutexWrapperTests, getterTryEmpty) {
    MutexWrapper<int> wrapper(0);
    auto result = wrapper.getterTry();
    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value(), 0);
}

TEST_F(MutexWrapperTests, setterValue) {
    MutexWrapper<int> wrapper;
    wrapper.setter(999);
    ASSERT_EQ(wrapper.getter(), 999);
}

TEST_F(MutexWrapperTests, setterReference) {
    MutexWrapper<int> wrapper;
    int value = 777;
    wrapper.setter(value);
    ASSERT_EQ(wrapper.getter(), 777);
}

TEST_F(MutexWrapperTests, setterString) {
    MutexWrapper<std::string> wrapper;
    std::string value = "Test String";
    wrapper.setter(value);
    ASSERT_EQ(wrapper.getter(), "Test String");
}

TEST_F(MutexWrapperTests, setterMultipleValues) {
    MutexWrapper<int> wrapper;
    wrapper.setter(1);
    wrapper.setter(2);
    wrapper.setter(3);
    ASSERT_EQ(wrapper.getter(), 3);
}

TEST_F(MutexWrapperTests, assignmentOperatorValue) {
    MutexWrapper<int> wrapper;
    wrapper = 456;
    ASSERT_EQ(wrapper.getter(), 456);
}

TEST_F(MutexWrapperTests, assignmentOperatorReference) {
    MutexWrapper<int> wrapper;
    int value = 789;
    wrapper = value;
    ASSERT_EQ(wrapper.getter(), 789);
}

TEST_F(MutexWrapperTests, assignmentOperatorString) {
    MutexWrapper<std::string> wrapper;
    std::string value = "Assigned";
    wrapper = value;
    ASSERT_EQ(wrapper.getter(), "Assigned");
}

TEST_F(MutexWrapperTests, dereferenceOperator) {
    MutexWrapper<int> wrapper;
    wrapper.setter(111);
    int result = *wrapper;
    ASSERT_EQ(result, 111);
}

TEST_F(MutexWrapperTests, dereferenceOperatorString) {
    MutexWrapper<std::string> wrapper;
    std::string value = "Dereference Test";
    wrapper.setter(value);
    std::string result = *wrapper;
    ASSERT_EQ(result, "Dereference Test");
}

TEST_F(MutexWrapperTests, modifyBasic) {
    MutexWrapper<int> wrapper;
    wrapper.setter(10);
    auto ref = wrapper.modify();
    ref.get() = 20;
    wrapper.finishModification();
    ASSERT_EQ(wrapper.getter(), 20);
}

TEST_F(MutexWrapperTests, modifyString) {
    MutexWrapper<std::string> wrapper;
    std::string initial = "Initial";
    wrapper.setter(initial);
    auto ref = wrapper.modify();
    ref.get() = "Modified";
    wrapper.finishModification();
    ASSERT_EQ(wrapper.getter(), "Modified");
}

TEST_F(MutexWrapperTests, modifyIncrement) {
    MutexWrapper<int> wrapper;
    wrapper.setter(5);
    auto ref = wrapper.modify();
    ref.get()++;
    wrapper.finishModification();
    ASSERT_EQ(wrapper.getter(), 6);
}

TEST_F(MutexWrapperTests, finishModificationSafety) {
    MutexWrapper<int> wrapper;
    wrapper.setter(1);
    wrapper.finishModification();
    ASSERT_EQ(wrapper.getter(), 1);
}

TEST_F(MutexWrapperTests, modifyFunction) {
    MutexWrapper<int> wrapper;
    wrapper.setter(100);
    wrapper.modify([](int& val) { val *= 2; });
    ASSERT_EQ(wrapper.getter(), 200);
}

TEST_F(MutexWrapperTests, modifyFunctionString) {
    MutexWrapper<std::string> wrapper;
    std::string initial = "Hello";
    wrapper.setter(initial);
    wrapper.modify([](std::string& str) { str += " World"; });
    ASSERT_EQ(wrapper.getter(), "Hello World");
}

TEST_F(MutexWrapperTests, modifyFunctionComplex) {
    MutexWrapper<std::vector<int>> wrapper;
    std::vector<int> vec = {1, 2, 3};
    wrapper.setter(vec);
    wrapper.modify([](std::vector<int>& v) {
        v.push_back(4);
        v.push_back(5);
    });
    std::vector<int> result = wrapper.getter();
    ASSERT_EQ(result.size(), 5);
    ASSERT_EQ(result[3], 4);
    ASSERT_EQ(result[4], 5);
}

TEST_F(MutexWrapperTests, accessFunction) {
    MutexWrapper<std::string> wrapper;
    std::string value = "Test Access";
    wrapper.setter(value);
    size_t length = wrapper.access<size_t>(
        [](const std::string& str) { return str.length(); });
    ASSERT_EQ(length, 11);
}

TEST_F(MutexWrapperTests, accessFunctionInt) {
    MutexWrapper<int> wrapper;
    wrapper.setter(42);
    bool isEven =
        wrapper.access<bool>([](const int& val) { return val % 2 == 0; });
    ASSERT_TRUE(isEven);
}

TEST_F(MutexWrapperTests, accessFunctionVector) {
    MutexWrapper<std::vector<int>> wrapper;
    std::vector<int> vec = {1, 2, 3, 4, 5};
    wrapper.setter(vec);
    int sum = wrapper.access<int>([](const std::vector<int>& v) {
        int total = 0;
        for (int val : v) {
            total += val;
        }
        return total;
    });
    ASSERT_EQ(sum, 15);
}

TEST_F(MutexWrapperTests, accesscpyFunction) {
    MutexWrapper<std::string> wrapper;
    std::string value = "Copy Access";
    wrapper.setter(value);
    std::string upper = wrapper.accesscpy<std::string>([](std::string& str) {
        for (char& c : str) {
            c = std::toupper(c);
        }
        return str;
    });
    ASSERT_EQ(upper, "COPY ACCESS");
    ASSERT_EQ(wrapper.getter(), "COPY ACCESS");
}

TEST_F(MutexWrapperTests, accesscpyFunctionInt) {
    MutexWrapper<int> wrapper;
    wrapper.setter(10);
    int doubled = wrapper.accesscpy<int>([](int& val) {
        val *= 2;
        return val;
    });
    ASSERT_EQ(doubled, 20);
    ASSERT_EQ(wrapper.getter(), 20);
}

TEST_F(MutexWrapperTests, threadSafetySetter) {
    MutexWrapper<int> wrapper;
    std::atomic<int> counter(0);
    std::vector<std::thread> threads;

    for (int i = 0; i < 10; ++i) {
        threads.emplace_back([&wrapper, &counter, i]() {
            wrapper.setter(i);
            counter++;
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    ASSERT_EQ(counter.load(), 10);
    int finalValue = wrapper.getter();
    ASSERT_GE(finalValue, 0);
    ASSERT_LE(finalValue, 9);
}

TEST_F(MutexWrapperTests, threadSafetyGetter) {
    MutexWrapper<int> wrapper;
    wrapper.setter(42);
    std::atomic<int> successCount(0);
    std::vector<std::thread> threads;

    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([&wrapper, &successCount]() {
            int value = wrapper.getter();
            if (value == 42) {
                successCount++;
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    ASSERT_EQ(successCount.load(), 5);
}

TEST_F(MutexWrapperTests, threadSafetyModify) {
    MutexWrapper<int> wrapper;
    wrapper.setter(0);
    std::vector<std::thread> threads;

    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([&wrapper]() {
            wrapper.modify([](int& val) {
                for (int j = 0; j < 100; ++j) {
                    val++;
                }
            });
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    ASSERT_EQ(wrapper.getter(), 500);
}

TEST_F(MutexWrapperTests, mixedOperations) {
    MutexWrapper<int> wrapper;
    wrapper = 10;
    wrapper.setter(20);
    int value1 = *wrapper;
    wrapper.modify([](int& val) { val += 5; });
    int value2 = wrapper.getter();

    ASSERT_EQ(value1, 20);
    ASSERT_EQ(value2, 25);
}

TEST_F(MutexWrapperTests, complexType) {
    struct TestStruct {
        int a;
        std::string b;
        bool operator==(const TestStruct& other) const {
            return a == other.a && b == other.b;
        }
    };

    MutexWrapper<TestStruct> wrapper;
    TestStruct value = {42, "test"};
    wrapper.setter(value);

    TestStruct result = wrapper.getter();
    ASSERT_EQ(result.a, 42);
    ASSERT_EQ(result.b, "test");
}

TEST_F(MutexWrapperTests, modifyComplexType) {
    struct TestStruct {
        int count;
        std::vector<int> values;
    };

    MutexWrapper<TestStruct> wrapper;
    TestStruct initial = {0, {}};
    wrapper.setter(initial);

    wrapper.modify([](TestStruct& s) {
        s.count = 3;
        s.values = {1, 2, 3};
    });

    TestStruct result = wrapper.getter();
    ASSERT_EQ(result.count, 3);
    ASSERT_EQ(result.values.size(), 3);
    ASSERT_EQ(result.values[0], 1);
    ASSERT_EQ(result.values[2], 3);
}

TEST_F(MutexWrapperTests, accessComplexType) {
    MutexWrapper<std::vector<std::string>> wrapper;
    std::vector<std::string> vec = {"hello", "world", "test"};
    wrapper.setter(vec);

    size_t totalLength =
        wrapper.access<size_t>([](const std::vector<std::string>& v) {
            size_t total = 0;
            for (const auto& str : v) {
                total += str.length();
            }
            return total;
        });

    ASSERT_EQ(totalLength, 14);
}
