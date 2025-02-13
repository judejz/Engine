#ifndef BIND_BASE_H
#define BIND_BASE_H

namespace keels {
    class BindingBase {
    public:
        BindingBase() = default;
        virtual ~BindingBase() = default;
        virtual void initInstances() = 0;
    };
}
#endif  // BIND_BASE_H
