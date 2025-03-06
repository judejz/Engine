#include "binding.h"
#include "gtest/gtest.h"


using namespace keels;


class FooBinding : public BindingBase {
public:
    virtual BindingType getType() override {
        return BindingType::FooBinding;
    }

    static FooBinding& getInstance() {
        static std::unique_ptr<FooBinding> instance;
        if (!instance) {
            instance = std::make_unique<FooBinding>();
            // BindingBase::checkInstance(instance);
        }
        return *instance;
    }

    // static std::shred_ptr<FooBinding> instance_;
};

// std::shared_ptr<FooBinding> FooBinding::instance_ = nullptr;

class FooLibraryBinding : public FooBinding {
public:
    BindingType getType() override {
        return BindingType::FooLibraryBinding;
    }

    static FooBinding& ensureInitialized() {
        // if (!instance_) {
        //     new FooLibraryBinding();
        // }
        return getInstance();
    }

private:
    FooLibraryBinding() {
        initInstances();
    }

    void initInstances() {}
};

TEST(BindingBaseTest, debugBindingType) {
    EXPECT_EQ(BindingBase::debugBindingType(), std::nullopt);

    FooLibraryBinding::ensureInitialized();

    // TODO: debugBindingType
    // EXPECT_EQ(FooLibraryBinding::getInstance().getType(), BindingType::FooLibraryBinding);
}
