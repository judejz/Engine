#ifndef TMPCLASS_H
#define TMPCLASS_H

namespace keels {
class tmpclass {
public:
    virtual ~tmpclass() = default;

    // 虚拟方法，要求派生类实现
    virtual void initInstances() = 0;
    virtual void initializationComplete() = 0;
};
}

#endif // TMPCLASS_H