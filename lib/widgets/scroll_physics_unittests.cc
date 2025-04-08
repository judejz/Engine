#include <gtest/gtest.h>
#include "flutter/lib/widgets/scroll_physics.h"

namespace keels {
class TestScrollPhysics : public ScrollPhysics {
public:
    TestScrollPhysics(const std::string& name, const std::shared_ptr<ScrollPhysics>& parent = nullptr)
        : ScrollPhysics(parent), name(name) {}

    const std::shared_ptr<ScrollPhysics> applyTo(const std::shared_ptr<ScrollPhysics>& ancestor = nullptr) override {
        return std::static_pointer_cast<ScrollPhysics>(std::make_shared<TestScrollPhysics>(
            name,
            parent != nullptr ? parent->applyTo(ancestor) : ancestor
        ));
    }

    // Returns the parent as a TestScrollPhysics object
    std::shared_ptr<TestScrollPhysics> getNamedParent() const {
        return std::static_pointer_cast<TestScrollPhysics>(parent);
    }

    // Returns the concatenated names of this and all parent physics objects
    std::string getNames() const {
        if (parent == nullptr) {
            return name;
        }
        return name + " " + getNamedParent()->getNames();
    }

    // Converts the object to a string representation
    std::string toString() const {
        std::string str = "TestScrollPhysics(" + name + ")";
        if (parent != nullptr) {
            str += " -> " + parent->toString();
        }
        return str;
    }

    std::string name;
};

// Test fixture for TestScrollPhysics
class TestScrollPhysicsTest : public ::testing::Test {
protected:
    void SetUp() override {
        a = std::make_shared<TestScrollPhysics>("a");
        b = std::make_shared<TestScrollPhysics>("b");
        c = std::make_shared<TestScrollPhysics>("c");
        d = std::make_shared<TestScrollPhysics>("d");
        e = std::make_shared<TestScrollPhysics>("e");
    }

    std::shared_ptr<TestScrollPhysics> a, b, c, d, e;
};

// Test case for applyTo() method
TEST(TestScrollPhysicsTest, ScrollPhysicsApplyTo) {
    auto a = std::make_shared<TestScrollPhysics>("a");
    auto b = std::make_shared<TestScrollPhysics>("b");
    auto c = std::make_shared<TestScrollPhysics>("c");
    auto d = std::make_shared<TestScrollPhysics>("d");
    auto e = std::make_shared<TestScrollPhysics>("e");

    EXPECT_EQ(a->parent, nullptr);
    EXPECT_EQ(b->parent, nullptr);
    EXPECT_EQ(c->parent, nullptr);

    auto ab = std::static_pointer_cast<TestScrollPhysics>(a->applyTo(b));
    EXPECT_EQ(ab->getNames(), "a b");

    auto abc = std::static_pointer_cast<TestScrollPhysics>(ab->applyTo(c));
    EXPECT_EQ(abc->getNames(), "a b c");

    auto de = std::static_pointer_cast<TestScrollPhysics>(d->applyTo(e));
    EXPECT_EQ(de->getNames(), "d e");

    auto abcde = std::static_pointer_cast<TestScrollPhysics>(abc->applyTo(de));
    EXPECT_EQ(abcde->getNames(), "a b c d e");
}
} // namespace keels