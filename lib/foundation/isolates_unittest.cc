#include "isolates.h"
#include <gtest/gtest.h>

int64_t test1(int64_t value) {
  return value + 1;
}

int64_t test2(int64_t value) {
    // TODO throw error
    // throw 2;
    std::cerr << "test2 throw error" << std::endl;
    std::exit(2);
    return value + 1;
}

int64_t test3(int64_t value) {
    std::exit(0);
    return value + 1;
}

int64_t test4(int64_t value) {
    // TODO
    // Isolate.current.kill();
    return value + 1;
}

int64_t test5(int64_t value) {
    // TODO
    // Isolate.current.kill(priority : Isolate.immediate);
    std::exit(0);
    return value + 1;
}

std::future<int64_t> test1Async(int64_t value) {
    std::promise<int64_t> promise;
    std::future<int64_t> future = promise.get_future();
    promise.set_value(value + 1);
    return future;
}

std::future<int64_t> test2Async(int64_t value) {   
    std::promise<int64_t> promise;
    std::future<int64_t> future = promise.get_future();
    promise.set_value(value + 1);

    // TODO throw error
    // throw 2;
    std::cerr << "test2Async throw error" << std::endl;
    std::exit(2);

    return future;
}

std::future<int64_t> test3Async(int64_t value) {
    std::promise<int64_t> promise;
    std::future<int64_t> future = promise.get_future();
    promise.set_value(value + 1);

    std::exit(0);
    
    return future;
}

std::future<int64_t> test4Async(int64_t value) {
    std::promise<int64_t> promise;
    std::future<int64_t> future = promise.get_future();
    promise.set_value(value + 1);

    // TODO
    // Isolate.current.kill();

    return future;
}

std::future<int64_t> test5Async(int64_t value) {
    std::promise<int64_t> promise;
    std::future<int64_t> future = promise.get_future();
    promise.set_value(value + 1);

    // TODO
    // Isolate.current.kill(priority : Isolate.immediate);
    std::exit(0);

    return future;
}

std::future<int64_t> test1CallCompute(int64_t value) {
    return ::keels::compute<int64_t, int64_t>(test1, value);
}

std::future<int64_t> test2CallCompute(int64_t value) {
    return ::keels::compute<int64_t, int64_t>(test2, value);
}

std::future<int64_t> test3CallCompute(int64_t value) {
    return ::keels::compute<int64_t, int64_t>(test3, value);
}

std::future<int64_t> test4CallCompute(int64_t value) {
    return ::keels::compute<int64_t, int64_t>(test4, value);
}

std::future<int64_t> test5CallCompute(int64_t value) {
    return ::keels::compute<int64_t, int64_t>(test5, value);
}

class ComputeTestSubject {
public:
    ComputeTestSubject(int64_t base, const std::any& additional = std::any()) : base(base), additional(additional) {}

    int64_t method(int64_t x) { 
        return base * x; 
    }

    static int64_t staticMethod(int64_t square) { 
        return square * square; 
    }
    
    int64_t base;
    std::any additional;
};

std::future<int64_t> computeStaticMethod(int64_t square) {
    return ::keels::compute<int64_t, int64_t>(ComputeTestSubject::staticMethod, square);
}

std::future<int64_t> computeClosure(int64_t square) {
    return ::keels::compute<int64_t, int64_t>([square](int64_t value){ return square * square; }, 0);
}

std::future<int64_t> computeInstanceMethod(int64_t square) {
    ComputeTestSubject subject = ComputeTestSubject(square);
    return ::keels::compute<int64_t, int64_t>([&subject](int64_t square){return subject.method(square);}, square);
}

std::optional<std::string> testDebugName(const std::string& debugName) {
  return "Isolate.current.debugName";
}

std::optional<int64_t> testReturnNull(int64_t value) {
  return std::nullopt;
}

TEST(IsolatesTest, ComputeTest) {
    EXPECT_EQ((::keels::compute<int64_t, int64_t>(test1, 0).get()), static_cast<int64_t>(1));

    EXPECT_EXIT((::keels::compute<int64_t, int64_t>(test2, 0).get()), ::testing::ExitedWithCode(2), ".*test2 throw error.*");

    EXPECT_EXIT((::keels::compute<int64_t, int64_t>(test3, 0).get()), ::testing::ExitedWithCode(0), "");

    EXPECT_EQ((::keels::compute<int64_t, int64_t>(test4, 0).get()), static_cast<int64_t>(1));

    EXPECT_EXIT((::keels::compute<int64_t, int64_t>(test5, 0).get()), ::testing::ExitedWithCode(0), "");

    EXPECT_EQ((::keels::compute<int64_t, int64_t>(test1Async, 0).get()), 1);

    EXPECT_EXIT((::keels::compute<int64_t, int64_t>(test2Async, 0).get()), ::testing::ExitedWithCode(2), ".*test2Async throw error.*");
    
    EXPECT_EXIT((::keels::compute<int64_t, int64_t>(test3Async, 0).get()), ::testing::ExitedWithCode(0), "");

    EXPECT_EQ((::keels::compute<int64_t, int64_t>(test4Async, 0).get()), static_cast<int64_t>(1));

    EXPECT_EXIT((::keels::compute<int64_t, int64_t>(test5Async, 0).get()), ::testing::ExitedWithCode(0), "");

    EXPECT_EQ((::keels::compute<int64_t, int64_t>(test1CallCompute, 0).get()), static_cast<int64_t>(1));

    EXPECT_EXIT((::keels::compute<int64_t, int64_t>(test2CallCompute, 0).get()), ::testing::ExitedWithCode(2), ".*test2 throw error.*");

    EXPECT_EXIT((::keels::compute<int64_t, int64_t>(test3CallCompute, 0).get()), ::testing::ExitedWithCode(0), "");

    EXPECT_EQ((::keels::compute<int64_t, int64_t>(test4CallCompute, 0).get()), static_cast<int64_t>(1));

    EXPECT_EXIT((::keels::compute<int64_t, int64_t>(test5CallCompute, 0).get()), ::testing::ExitedWithCode(0), "");

    EXPECT_EQ((computeStaticMethod(10).get()), 100);

    EXPECT_EQ((computeClosure(10).get()), 100);

    EXPECT_EQ((computeInstanceMethod(10).get()), 100);

    EXPECT_FALSE((::keels::compute<int64_t, std::optional<int64_t>>(testReturnNull, 0).get().has_value()));
}