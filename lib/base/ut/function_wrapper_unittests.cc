#include "function_wrapper.h"
#include <gtest/gtest.h>
#include <string>

// Test case for free functions.
TEST(FunctionWrapperTest, FreeFunction) {
    auto func = [](int a, int b) -> int { return a + b; };
    FunctionWrapper<int(int, int)> wrapper(func);
    ASSERT_TRUE(wrapper);
    ASSERT_EQ(wrapper(2, 3), 5);
}

// Test case for void return type.
TEST(FunctionWrapperTest, VoidFunction) {
    int result = 0;
    auto func = [&](int a) { result = a * 2; };
    FunctionWrapper<void(int)> wrapper(func);
    ASSERT_TRUE(wrapper);
    wrapper(5);
    ASSERT_EQ(result, 10);
}

// Test case for lambdas.
TEST(FunctionWrapperTest, Lambda) {
    int x = 5;
    auto lambda = [x](int y) -> int { return x + y; };
    FunctionWrapper<int(int)> wrapper(lambda);
    ASSERT_TRUE(wrapper);
    ASSERT_EQ(wrapper(3), 8);
}

// Test case for member functions (const).
struct MyClass {
    int value;
    int getValue() const { return value; }
    void setValue(int v)  { value = v; }
    int add(int a, int b) const {return a + b + value;}

};

TEST(FunctionWrapperTest, ConstMemberFunction) {
    MyClass obj{10};
    auto wrapper = make_wrapper(obj, &MyClass::getValue);
    ASSERT_TRUE(wrapper);
    ASSERT_EQ(wrapper(), 10);
}

// Test case for member functions (non-const).
TEST(FunctionWrapperTest, NonConstMemberFunction) {
    MyClass obj{10};
     auto wrapper = make_wrapper(std::ref(obj), &MyClass::setValue); // 需要 std::ref
    ASSERT_TRUE(wrapper);
    wrapper(20);
    ASSERT_EQ(obj.value, 20);
}

TEST(FunctionWrapperTest, NonConstMemberFunction2) {
    MyClass obj{10};
    auto wrapper = make_wrapper(&obj, &MyClass::setValue);
    ASSERT_TRUE(wrapper);
    wrapper(20);
    ASSERT_EQ(obj.value, 20);
}

TEST(FunctionWrapperTest, ConstMemberFunctionWithArgs)
{
    MyClass obj {100};
    auto wrapper = make_wrapper(obj, &MyClass::add);
     ASSERT_TRUE(wrapper);
    ASSERT_EQ(wrapper(1, 2), 103);
}

// Test case for comparing FunctionWrappers.
TEST(FunctionWrapperTest, Comparison) {
    auto func1 = [](int a) -> int { return a * 2; };
    auto func2 = [](int a) -> int { return a * 3; };

    FunctionWrapper<int(int)> wrapper1(func1);
    FunctionWrapper<int(int)> wrapper2(func2);
    FunctionWrapper<int(int)> wrapper3(func1);

    ASSERT_NE(wrapper1, wrapper2);
     ASSERT_NE(wrapper1.id(), wrapper2.id());
}

TEST(FunctionWrapperTest, EmptyWrapper)
{
    FunctionWrapper<int(int)> wrapper;
    ASSERT_FALSE(wrapper);
}

TEST(FunctionWrapperTest, MakeWrapper) {
    auto func = [](int a, double b) {return  a + b;};
    auto wrapper = make_wrapper(func);
    ASSERT_TRUE(wrapper);
    ASSERT_EQ(wrapper(1, 2.5), 3.5);
}