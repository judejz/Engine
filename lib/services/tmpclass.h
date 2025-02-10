#ifndef TMPCLASS_H
#define TMPCLASS_H

namespace keels {
class tmpclass {
public:
    virtual ~tmpclass() = default;

    virtual void initInstances() = 0;
    virtual void initializationComplete() = 0;
};
}

#endif // TMPCLASS_H