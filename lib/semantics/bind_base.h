//
// Created by gaoxiang on 2025/1/26.
//

#ifndef BIND_BASE_H
#define BIND_BASE_H

namespace keels {
    class BindingBase {
    public:
        BindingBase() = default;
        virtual ~BindingBase() = default;
        virtual void initInstances();
        static void checkInstance();
    };
}
#endif  // BIND_BASE_H
