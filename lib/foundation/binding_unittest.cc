#include "binding.h"
#include "gtest/gtest.h"


using namespace keels;


class FooBinding : public BindingBase {
public:
    virtual BindingType getType() override {
        return BindingType::FooBinding;
    }

    static FooBinding* getInstance() {
        
        return BindingBase::checkInstance(instance_);
    }

    static FooBinding* instance_;
};

FooBinding* FooBinding::instance_ = nullptr;

class FooLibraryBinding : public FooBinding {
public:
    BindingType getType() override {
        return BindingType::FooLibraryBinding;
    }

    static FooBinding* ensureInitialized() {
        if (!instance_) {
            new FooLibraryBinding();
        }
        return getInstance();
    }

private:
    FooLibraryBinding() {
        initInstances();
    }

    void initInstances() {
        instance_ = this;
    }
};

TEST(BindingBaseTest, debugBindingType) {
    EXPECT_EQ(BindingBase::debugBindingType(), std::nullopt);

    FooLibraryBinding::ensureInitialized();

    EXPECT_EQ(FooLibraryBinding::getInstance()->getType(), BindingType::FooLibraryBinding);
}
