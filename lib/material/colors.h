#ifndef MATERIAL_COLORS_H
#define MATERIAL_COLORS_H

#include "flutter/lib/ui/painting.h"
#include "flutter/lib/painting/color.h"
#include "flutter/lib/painting/colors.h"

namespace keels {
    // abstract and final
    class Colors {
    public:
        static const Color black;

        static const Color white;
    };

    class MaterialColor : public ColorSwatch<int> {};
}

#endif // MATERIAL_COLORS_H