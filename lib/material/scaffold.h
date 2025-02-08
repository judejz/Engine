#ifndef SCAFFOLD_H
#define SCAFFOLD_H

#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/foundation/key.h"
#include "flutter/lib/base/geometry.h"

namespace keels {
    // immutable
    class ScaffoldGeometry {
    public:
        // 常量构造函数
        constexpr ScaffoldGeometry(const double* bottomNavigationBarTop, const Rect* floatingActionButtonArea) :
            bottomNavigationBarTop_(bottomNavigationBarTop), floatingActionButtonArea_(floatingActionButtonArea) {}
    private:
        [[maybe_unused]] const double* bottomNavigationBarTop_;

        [[maybe_unused]] const Rect* floatingActionButtonArea_;
    };
}

#endif // SCAFFOLD_H