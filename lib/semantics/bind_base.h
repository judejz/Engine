#ifndef BIND_BASE_H
#define BIND_BASE_H

namespace keels {
    // TODO 临时定义，待foundation合入后适配
    class BindingBase {
    public:
        BindingBase() = default;
        virtual ~BindingBase() = default;
        virtual void initInstances() = 0;
    };
}
#endif  // BIND_BASE_H
