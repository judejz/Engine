#ifndef SLIDER_THEME_H
#define SLIDER_THEME_H

#include "material_state.h"
#include "slider.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/geometry.h"
#include "flutter/lib/painting/border_radius.h"
#include "flutter/lib/painting/color.h"
#include "flutter/lib/painting/text_style.h"
#include "flutter/lib/services/mouse_cursor.h"
#include <optional>
#include <memory>
#include <functional>

namespace keels {
    // abstract
    class SliderComponentShape {
    public:
        SliderComponentShape() = default;

        virtual ~SliderComponentShape() = 0;
    };

    // abstract
    class SliderTickMarkShape {
    public:
        SliderTickMarkShape() = default;

        virtual ~SliderTickMarkShape() = 0;
    };

    // abstract
    class SliderTrackShape {
    public:
        SliderTrackShape() = default;

        virtual ~SliderTrackShape() = 0;
    };

    // abstract
    class RangeSliderTickMarkShape {
    public:
        RangeSliderTickMarkShape() = default;

        virtual ~RangeSliderTickMarkShape() = 0;
    };

    // abstract
    class RangeSliderThumbShape {
    public:
        RangeSliderThumbShape() = default;

        virtual ~RangeSliderThumbShape() = 0;
    };


    // abstract
    class RangeSliderTrackShape {
    public:
        RangeSliderTrackShape() = default;

        virtual ~RangeSliderTrackShape() = 0;
    };

    // abstract
    class RangeSliderValueIndicatorShape {
    public:
        RangeSliderValueIndicatorShape() = default;

        virtual ~RangeSliderValueIndicatorShape() = 0;
    };

    enum class ShowValueIndicator {
      // The value indicator will only be shown for discrete sliders (sliders
      // where [Slider.divisions] is non-null).
      onlyForDiscrete,

      // The value indicator will only be shown for continuous sliders (sliders
      // where [Slider.divisions] is null).
      onlyForContinuous,

      // The value indicator will be shown for all types of sliders.
      always,

      // The value indicator will never be shown.
      never
    };

    enum class Thumb {
      /// Left-most thumb for [TextDirection.ltr], otherwise, right-most thumb.
      start,

      /// Right-most thumb for [TextDirection.ltr], otherwise, left-most thumb.
      end
    };

    // immutable
    class RangeValues {};

    using RangeThumbSelector = std::function<std::optional<Thumb>(
        TextDirection,
        RangeValues,
        double,
        Size,
        Size,
        double
    )>;

    using MouseCursorMaterialStateProperty = std::optional<std::shared_ptr<MaterialStateProperty<std::optional<std::shared_ptr<MouseCursor>>>>>;

    // immutable, with Diagnosticable
    class SliderThemeData {
    public:
        SliderThemeData() = default;

        constexpr SliderThemeData(
            const std::optional<double>& trackHeight,
            const std::optional<Color>& activeTrackColor,
            const std::optional<Color>& inactiveTrackColor,
            const std::optional<Color>& secondaryActiveTrackColor,
            const std::optional<Color>& disabledActiveTrackColor,
            const std::optional<Color>& disabledInactiveTrackColor,
            const std::optional<Color>& disabledSecondaryActiveTrackColor,
            const std::optional<Color>& activeTickMarkColor,
            const std::optional<Color>& inactiveTickMarkColor,
            const std::optional<Color>& disabledActiveTickMarkColor,
            const std::optional<Color>& disabledInactiveTickMarkColor,
            const std::optional<Color>& thumbColor,
            const std::optional<Color>& overlappingShapeStrokeColor,
            const std::optional<Color>& disabledThumbColor,
            const std::optional<Color>& overlayColor,
            const std::optional<Color>& valueIndicatorColor,
            const std::optional<Color>& valueIndicatorStrokeColor,
            const std::optional<std::shared_ptr<SliderComponentShape>>& overlayShape,
            const std::optional<std::shared_ptr<SliderTickMarkShape>>& tickMarkShape,
            const std::optional<std::shared_ptr<SliderComponentShape>>& thumbShape,
            const std::optional<std::shared_ptr<SliderTrackShape>>& trackShape,
            const std::optional<std::shared_ptr<SliderComponentShape>>& valueIndicatorShape,
            const std::optional<std::shared_ptr<RangeSliderTickMarkShape>>& rangeTickMarkShape,
            const std::optional<std::shared_ptr<RangeSliderThumbShape>>& rangeThumbShape,
            const std::optional<std::shared_ptr<RangeSliderTrackShape>>& rangeTrackShape,
            const std::optional<std::shared_ptr<RangeSliderValueIndicatorShape>>& rangeValueIndicatorShape,
            const std::optional<ShowValueIndicator>& showValueIndicator,
            const std::optional<std::shared_ptr<TextStyle>>& valueIndicatorTextStyle,
            const std::optional<double>& minThumbSeparation,
            const std::optional<std::shared_ptr<RangeThumbSelector>>& thumbSelector,
            const MouseCursorMaterialStateProperty& mouseCursor,
            const std::optional<SliderInteraction>& allowedInteraction
        );
    private:
        std::optional<double> trackHeight_;
        std::optional<Color> activeTrackColor_;
        std::optional<Color> inactiveTrackColor_;
        std::optional<Color> secondaryActiveTrackColor_;
        std::optional<Color> disabledActiveTrackColor_;
        std::optional<Color> disabledInactiveTrackColor_;
        std::optional<Color> disabledSecondaryActiveTrackColor_;
        std::optional<Color> activeTickMarkColor_;
        std::optional<Color> inactiveTickMarkColor_;
        std::optional<Color> disabledActiveTickMarkColor_;
        std::optional<Color> disabledInactiveTickMarkColor_;
        std::optional<Color> thumbColor_;
        std::optional<Color> overlappingShapeStrokeColor_;
        std::optional<Color> disabledThumbColor_;
        std::optional<Color> overlayColor_;
        std::optional<Color> valueIndicatorColor_;
        std::optional<Color> valueIndicatorStrokeColor_;
        std::optional<std::shared_ptr<SliderComponentShape>> overlayShape_;
        std::optional<std::shared_ptr<SliderTickMarkShape>> tickMarkShape_;
        std::optional<std::shared_ptr<SliderComponentShape>> thumbShape_;
        std::optional<std::shared_ptr<SliderTrackShape>> trackShape_;
        std::optional<std::shared_ptr<SliderComponentShape>> valueIndicatorShape_;
        std::optional<std::shared_ptr<RangeSliderTickMarkShape>> rangeTickMarkShape_;
        std::optional<std::shared_ptr<RangeSliderThumbShape>> rangeThumbShape_;
        std::optional<std::shared_ptr<RangeSliderTrackShape>> rangeTrackShape_;
        std::optional<std::shared_ptr<RangeSliderValueIndicatorShape>> rangeValueIndicatorShape_;
        std::optional<ShowValueIndicator> showValueIndicator_;
        std::optional<std::shared_ptr<TextStyle>> valueIndicatorTextStyle_;
        std::optional<double> minThumbSeparation_;
        std::optional<std::shared_ptr<RangeThumbSelector>> thumbSelector_;
        std::optional<std::shared_ptr<MaterialStateProperty<std::optional<std::shared_ptr<MouseCursor>>>>> mouseCursor_;
        std::optional<SliderInteraction> allowedInteraction_;
    };

    // with BaseSliderTrackShape
    class RoundedRectSliderTrackShape : public SliderTrackShape {
    public:
        RoundedRectSliderTrackShape() = default;
    };

    // with BaseRangeSliderTrackShape
    class RoundedRectRangeSliderTrackShape : public RangeSliderTrackShape {
    public:
        RoundedRectRangeSliderTrackShape() = default;
    };

    class RoundSliderTickMarkShape : public SliderTickMarkShape {
    public:
        RoundSliderTickMarkShape() = default;

        constexpr RoundSliderTickMarkShape(const std::optional<double>& tickMarkRadius) : tickMarkRadius_(tickMarkRadius) {}

    private:
        const std::optional<double> tickMarkRadius_;
    };

    class RoundRangeSliderTickMarkShape : public RangeSliderTickMarkShape {
    public:
        RoundRangeSliderTickMarkShape() = default;

        constexpr RoundRangeSliderTickMarkShape(const std::optional<double>& tickMarkRadius) : tickMarkRadius_(tickMarkRadius) {}

    private:
        const std::optional<double> tickMarkRadius_;
    };

    class RoundSliderThumbShape : public SliderComponentShape {
    public:
        constexpr RoundSliderThumbShape(
            const double enabledThumbRadius_ = 10.0,
            const std::optional<double>& disabledThumbRadius_ = std::nullopt,
            const double elevation_ = 1.0,
            const double pressedElevation_ = 6.0
        );
    private:
        [[maybe_unused]] const double enabledThumbRadius_;

        const std::optional<double> disabledThumbRadius_;

        [[maybe_unused]] const double elevation_;

        [[maybe_unused]] const double pressedElevation_;
    };

    class RoundRangeSliderThumbShape : public RangeSliderThumbShape {
    public:
        constexpr RoundRangeSliderThumbShape(
            const double enabledThumbRadius_ = 10.0,
            const std::optional<double>& disabledThumbRadius_ = std::nullopt,
            const double elevation_ = 1.0,
            const double pressedElevation_ = 6.0
        );
    private:
        [[maybe_unused]] const double enabledThumbRadius_;

        const std::optional<double> disabledThumbRadius_;

        [[maybe_unused]] const double elevation_;

        [[maybe_unused]] const double pressedElevation_;
    };

    class RoundSliderOverlayShape : public SliderComponentShape {
    public:
        constexpr RoundSliderOverlayShape(const double overlayRadius = 24.0) : overlayRadius_(overlayRadius) {}
    private:
        [[maybe_unused]] const double overlayRadius_;
    };

    class RectangularSliderValueIndicatorShape : public SliderComponentShape {
    public:
        RectangularSliderValueIndicatorShape() = default;
    };

    class RectangularRangeSliderValueIndicatorShape : public RangeSliderValueIndicatorShape {
    public:
        RectangularRangeSliderValueIndicatorShape() = default;
    };

    class RectangularSliderValueIndicatorPathPainter {
    public:
        RectangularSliderValueIndicatorPathPainter() = default;
    };

    class PaddleSliderValueIndicatorShape : public SliderComponentShape {
    public:
        PaddleSliderValueIndicatorShape() = default;
    };

    class PaddleRangeSliderValueIndicatorShape : public RangeSliderValueIndicatorShape {
    public:
        PaddleRangeSliderValueIndicatorShape() = default;
    };

    class PaddleSliderValueIndicatorPathPainter {
    public:
        PaddleSliderValueIndicatorPathPainter() = default;
    };

    class DropSliderValueIndicatorShape : public SliderComponentShape {
    public:
        DropSliderValueIndicatorShape() = default;
    };

    class DropSliderValueIndicatorPathPainter {
    public:
        DropSliderValueIndicatorPathPainter() = default;
    };

} // namespace keels

#endif // SLIDER_THEME_H