#include "binding.h"
#include "gtest/gtest.h"


using namespace keels;


class FooBinding : public BindingBase {
public:
    virtual BindingType getType() override {
        return BindingType::FooBinding;
    }

    static std::shared_ptr<FooBinding> getInstance() {
        
        return BindingBase::checkInstance(instance_);
    }

    static std::shared_ptr<FooBinding> instance_;
};

std::shared_ptr<FooBinding> FooBinding::instance_ = nullptr;

class FooLibraryBinding : public FooBinding {
public:
    BindingType getType() override {
        return BindingType::FooLibraryBinding;
    }

    static std::shared_ptr<FooBinding> ensureInitialized() {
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
        instance_ = std::make_shared<FooLibraryBinding>(*this);
    }
};

TEST(BindingBaseTest, debugBindingType) {
    EXPECT_EQ(BindingBase::debugBindingType(), std::nullopt);

    FooLibraryBinding::ensureInitialized();

    EXPECT_EQ(FooLibraryBinding::getInstance()->getType(), BindingType::FooLibraryBinding);
}
