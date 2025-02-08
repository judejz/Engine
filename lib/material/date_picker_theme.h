#ifndef DATE_PICKER_THEME_H
#define DATE_PICKER_THEME_H

#include "input_decorator.h"
#include "material_state.h"
#include "button_style.h"
#include "flutter/lib/painting/color.h"
#include "flutter/lib/painting/text_style.h"
#include "flutter/lib/painting/borders.h"
#include "flutter/lib/foundation/diagnostics.h"

namespace keels {
    // TODO immutable, with Diagnosticable
    class DatePickerThemeData {
    public:
        constexpr DatePickerThemeData(
            const Color* backgroundColor,
            const double* elevation,
            const Color* shadowColor,
            const Color* surfaceTintColor,
            const ShapeBorder* shape,
            const Color* headerBackgroundColor,
            const Color* headerForegroundColor,
            const TextStyle* headerHeadlineStyle,
            const TextStyle* headerHelpStyle,
            const TextStyle* weekdayStyle,
            const TextStyle* dayStyle,
            const MaterialStateProperty<Color*>* dayForegroundColor,
            const MaterialStateProperty<Color*>* dayBackgroundColor,
            const MaterialStateProperty<Color*>* dayOverlayColor,
            const MaterialStateProperty<OutlinedBorder*>* dayShape,
            const MaterialStateProperty<Color*>* todayForegroundColor,
            const MaterialStateProperty<Color*>* todayBackgroundColor,
            const BorderSide* todayBorder,
            const TextStyle* yearStyle,
            const MaterialStateProperty<Color*>* yearForegroundColor,
            const MaterialStateProperty<Color*>* yearBackgroundColor,
            const MaterialStateProperty<Color*>* yearOverlayColor,
            const Color* rangePickerBackgroundColor,
            const double* rangePickerElevation,
            const Color* rangePickerShadowColor,
            const Color* rangePickerSurfaceTintColor,
            const ShapeBorder* rangePickerShape,
            const Color* rangePickerHeaderBackgroundColor,
            const Color* rangePickerHeaderForegroundColor,
            const TextStyle* rangePickerHeaderHeadlineStyle,
            const TextStyle* rangePickerHeaderHelpStyle,
            const Color* rangeSelectionBackgroundColor,
            const MaterialStateProperty<Color*>* rangeSelectionOverlayColor,
            const Color* dividerColor,
            const InputDecorationTheme* inputDecorationTheme,
            const ButtonStyle* cancelButtonStyle,
            const ButtonStyle* confirmButtonStyle
        ) : backgroundColor_(backgroundColor),
            elevation_(elevation),
            shadowColor_(shadowColor),
            surfaceTintColor_(surfaceTintColor),
            shape_(shape),
            headerBackgroundColor_(headerBackgroundColor),
            headerForegroundColor_(headerForegroundColor),
            headerHeadlineStyle_(headerHeadlineStyle),
            headerHelpStyle_(headerHelpStyle),
            weekdayStyle_(weekdayStyle),
            dayStyle_(dayStyle),
            dayForegroundColor_(dayForegroundColor),
            dayBackgroundColor_(dayBackgroundColor),
            dayOverlayColor_(dayOverlayColor),
            dayShape_(dayShape),
            todayForegroundColor_(todayForegroundColor),
            todayBackgroundColor_(todayBackgroundColor),
            todayBorder_(todayBorder),
            yearStyle_(yearStyle),
            yearForegroundColor_(yearForegroundColor),
            yearBackgroundColor_(yearBackgroundColor),
            yearOverlayColor_(yearOverlayColor),
            rangePickerBackgroundColor_(rangePickerBackgroundColor),
            rangePickerElevation_(rangePickerElevation),
            rangePickerShadowColor_(rangePickerShadowColor),
            rangePickerSurfaceTintColor_(rangePickerSurfaceTintColor),
            rangePickerShape_(rangePickerShape),
            rangePickerHeaderBackgroundColor_(rangePickerHeaderBackgroundColor),
            rangePickerHeaderForegroundColor_(rangePickerHeaderForegroundColor),
            rangePickerHeaderHeadlineStyle_(rangePickerHeaderHeadlineStyle),
            rangePickerHeaderHelpStyle_(rangePickerHeaderHelpStyle),
            rangeSelectionBackgroundColor_(rangeSelectionBackgroundColor),
            rangeSelectionOverlayColor_(rangeSelectionOverlayColor),
            dividerColor_(dividerColor),
            inputDecorationTheme_(inputDecorationTheme),
            cancelButtonStyle_(cancelButtonStyle),
            confirmButtonStyle_(confirmButtonStyle) {}
    private:
        [[maybe_unused]] const Color* backgroundColor_;
        [[maybe_unused]] const double* elevation_;
        [[maybe_unused]] const Color* shadowColor_;
        [[maybe_unused]] const Color* surfaceTintColor_;
        [[maybe_unused]] const ShapeBorder* shape_;
        [[maybe_unused]] const Color* headerBackgroundColor_;
        [[maybe_unused]] const Color* headerForegroundColor_;
        [[maybe_unused]] const TextStyle* headerHeadlineStyle_;
        [[maybe_unused]] const TextStyle* headerHelpStyle_;
        [[maybe_unused]] const TextStyle* weekdayStyle_;
        [[maybe_unused]] const TextStyle* dayStyle_;
        [[maybe_unused]] const MaterialStateProperty<Color*>* dayForegroundColor_;
        [[maybe_unused]] const MaterialStateProperty<Color*>* dayBackgroundColor_;
        [[maybe_unused]] const MaterialStateProperty<Color*>* dayOverlayColor_;
        [[maybe_unused]] const MaterialStateProperty<OutlinedBorder*>* dayShape_;
        [[maybe_unused]] const MaterialStateProperty<Color*>* todayForegroundColor_;
        [[maybe_unused]] const MaterialStateProperty<Color*>* todayBackgroundColor_;
        [[maybe_unused]] const BorderSide* todayBorder_;
        [[maybe_unused]] const TextStyle* yearStyle_;
        [[maybe_unused]] const MaterialStateProperty<Color*>* yearForegroundColor_;
        [[maybe_unused]] const MaterialStateProperty<Color*>* yearBackgroundColor_;
        [[maybe_unused]] const MaterialStateProperty<Color*>* yearOverlayColor_;
        [[maybe_unused]] const Color* rangePickerBackgroundColor_;
        [[maybe_unused]] const double* rangePickerElevation_;
        [[maybe_unused]] const Color* rangePickerShadowColor_;
        [[maybe_unused]] const Color* rangePickerSurfaceTintColor_;
        [[maybe_unused]] const ShapeBorder* rangePickerShape_;
        [[maybe_unused]] const Color* rangePickerHeaderBackgroundColor_;
        [[maybe_unused]] const Color* rangePickerHeaderForegroundColor_;
        [[maybe_unused]] const TextStyle* rangePickerHeaderHeadlineStyle_;
        [[maybe_unused]] const TextStyle* rangePickerHeaderHelpStyle_;
        [[maybe_unused]] const Color* rangeSelectionBackgroundColor_;
        [[maybe_unused]] const MaterialStateProperty<Color*>* rangeSelectionOverlayColor_;
        [[maybe_unused]] const Color* dividerColor_;
        [[maybe_unused]] const InputDecorationTheme* inputDecorationTheme_;
        [[maybe_unused]] const ButtonStyle* cancelButtonStyle_;
        [[maybe_unused]] const ButtonStyle* confirmButtonStyle_;
    };
}

#endif // DATE_PICKER_THEME_H