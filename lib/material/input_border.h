#ifndef INPUT_BORDER_H
#define INPUT_BORDER_H

#include "flutter/lib/painting/borders.h"
#include "flutter/lib/painting/border_radius.h"

namespace keels {
    // abstract
    class InputBorder : public ShapeBorder {
    public:
        [[maybe_unused]] const BorderSide borderSide_;

        InputBorder(const BorderSide& borderSide = BorderSide::none): borderSide_(borderSide) {}
    };

    class NoInputBorder : public InputBorder {
    public:
        NoInputBorder() : InputBorder(BorderSide::none) {}
    };

    class UnderlineInputBorder : public InputBorder {
    public:
        [[maybe_unused]] const BorderRadius borderRadius_;

        UnderlineInputBorder(
            const BorderSide& borderSide = BorderSide(),
            const BorderRadius& borderRadius = BorderRadius::only(keels::Radius::circular(4.0), keels::Radius::circular(4.0), keels::Radius::zero, keels::Radius::zero)
        ) : InputBorder(borderSide), borderRadius_(borderRadius) {}
    };


    class OutlineInputBorder : public InputBorder {
    public:
        [[maybe_unused]] const BorderRadius borderRadius_;

        [[maybe_unused]] const double gapPadding_;

        OutlineInputBorder(
            const BorderSide& borderSide = BorderSide(),
            const BorderRadius& borderRadius = BorderRadius::all(keels::Radius::circular(4.0)),
            const double gapPadding = 4.0
        ) : InputBorder(borderSide), borderRadius_(borderRadius), gapPadding_(gapPadding) {
            assert(gapPadding >= 0.0);
        }

    };
} // namespace keels

#endif // INPUT_BORDER_H0.