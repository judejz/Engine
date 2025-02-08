#ifndef INPUT_DECORATOR_H
#define INPUT_DECORATOR_H

#include <cassert>
#include <string>
#include <functional>

#include "input_border.h"
#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/painting/edge_insets.h"
#include "flutter/lib/painting/color.h"
#include "flutter/lib/painting/text_style.h"
#include "flutter/lib/painting/borders.h"
#include "flutter/lib/rendering/box.h"
#include "flutter/lib/core/duration.h"

namespace keels {
    // assert with message
    extern std::function<void(const bool expr, const std::string&)> assertPrint;

    // immutable
    class FloatingLabelAlignment {
    public:
        // const constructor
        constexpr FloatingLabelAlignment(double x) : x_(x) {
            assert(x_ >= -1.0 && x_ <= 1.0);
        }

        static const FloatingLabelAlignment start;

        static const FloatingLabelAlignment center;
    private:
        [[maybe_unused]] const double x_;
    };

    enum class FloatingLabelBehavior {
      NEVER, // The label will always be positioned within the content, or hidden.
      AUTO, // The label will float when the input is focused, or has content.
      ALWAYS // The label will always float above the content.
    };

    // immutable
    class InputDecoration {
    public:
        constexpr InputDecoration(
            const Color* iconColor,
            const std::string* labelText,
            const TextStyle* labelStyle,
            const TextStyle* floatingLabelStyle,
            const std::string* helperText,
            const TextStyle* helperStyle,
            const int* helperMaxLines,
            const std::string* hintText,
            const TextStyle* hintStyle,
            const TextDirection* hintTextDirection,
            const int* hintMaxLines,
            const Duration* hintFadeDuration,
            const std::string* errorText,
            const TextStyle* errorStyle,
            const int* errorMaxLines,
            const FloatingLabelBehavior* floatingLabelBehavior,
            const FloatingLabelAlignment* floatingLabelAlignment,
            const bool* isCollapsed,
            const bool* isDense,
            const EdgeInsetsGeometry* contentPadding,
            const BoxConstraints* prefixIconConstraints,
            const std::string* prefixText,
            const TextStyle* prefixStyle,
            const Color* prefixIconColor,
            const std::string* suffixText,
            const TextStyle* suffixStyle,
            const Color* suffixIconColor,
            const BoxConstraints* suffixIconConstraints,
            const std::string* counterText,
            const TextStyle* counterStyle,
            const bool* filled,
            const Color* fillColor,
            const Color* focusColor,
            const Color* hoverColor,
            const InputBorder* errorBorder,
            const InputBorder* focusedBorder,
            const InputBorder* focusedErrorBorder,
            const InputBorder* disabledBorder,
            const InputBorder* enabledBorder,
            const InputBorder* border,
            const std::string* semanticCounterText,
            const bool* alignLabelWithHint,
            const BoxConstraints* constraints,
            const bool enabled = true
        );

    private:
        // TODO remove member related to widget
        [[maybe_unused]] const Color* iconColor_;
        [[maybe_unused]] const std::string* labelText_;
        [[maybe_unused]] const TextStyle* labelStyle_;
        [[maybe_unused]] const TextStyle* floatingLabelStyle_;
        [[maybe_unused]] const std::string* helperText_;
        [[maybe_unused]] const TextStyle* helperStyle_;
        [[maybe_unused]] const int* helperMaxLines_;
        [[maybe_unused]] const std::string* hintText_;
        [[maybe_unused]] const TextStyle* hintStyle_;
        [[maybe_unused]] const TextDirection* hintTextDirection_;
        [[maybe_unused]] const int* hintMaxLines_;
        [[maybe_unused]] const Duration* hintFadeDuration_;
        [[maybe_unused]] const std::string* errorText_;
        [[maybe_unused]] const TextStyle* errorStyle_;
        [[maybe_unused]] const int* errorMaxLines_;
        [[maybe_unused]] const FloatingLabelBehavior* floatingLabelBehavior_;
        [[maybe_unused]] const FloatingLabelAlignment* floatingLabelAlignment_;
        [[maybe_unused]] const bool* isCollapsed_;
        [[maybe_unused]] const bool* isDense_;
        [[maybe_unused]] const EdgeInsetsGeometry* contentPadding_;
        [[maybe_unused]] const BoxConstraints* prefixIconConstraints_;
        [[maybe_unused]] const std::string* prefixText_;
        [[maybe_unused]] const TextStyle* prefixStyle_;
        [[maybe_unused]] const Color* prefixIconColor_;
        [[maybe_unused]] const std::string* suffixText_;
        [[maybe_unused]] const TextStyle* suffixStyle_;
        [[maybe_unused]] const Color* suffixIconColor_;
        [[maybe_unused]] const BoxConstraints* suffixIconConstraints_;
        [[maybe_unused]] const std::string* counterText_;
        [[maybe_unused]] const TextStyle* counterStyle_;
        [[maybe_unused]] const bool* filled_;
        [[maybe_unused]] const Color* fillColor_;
        [[maybe_unused]] const Color* focusColor_;
        [[maybe_unused]] const Color* hoverColor_;
        [[maybe_unused]] const InputBorder* errorBorder_;
        [[maybe_unused]] const InputBorder* focusedBorder_;
        [[maybe_unused]] const InputBorder* focusedErrorBorder_;
        [[maybe_unused]] const InputBorder* disabledBorder_;
        [[maybe_unused]] const InputBorder* enabledBorder_;
        [[maybe_unused]] const InputBorder* border_;
        [[maybe_unused]] const bool enabled_;
        [[maybe_unused]] const std::string* semanticCounterText_;
        [[maybe_unused]] const bool* alignLabelWithHint_;
        [[maybe_unused]] const BoxConstraints* constraints_;
    };

    // TODO immutable, with Diagnosticable
    class InputDecorationTheme {
    public:
        // const constructor
        constexpr InputDecorationTheme(
            const TextStyle* labelStyle,
            const TextStyle* floatingLabelStyle,
            const TextStyle* helperStyle,
            const int* helperMaxLines,
            const TextStyle* hintStyle,
            const Duration* hintFadeDuration,
            const TextStyle* errorStyle,
            const int* errorMaxLines,
            const EdgeInsetsGeometry* contentPadding,
            const Color* iconColor,
            const TextStyle* prefixStyle,
            const Color* prefixIconColor,
            const TextStyle* suffixStyle,
            const Color* suffixIconColor,
            const TextStyle* counterStyle,
            const Color* fillColor,
            const BorderSide* activeIndicatorBorder,
            const BorderSide* outlineBorder,
            const Color* focusColor,
            const Color* hoverColor,
            const InputBorder* errorBorder,
            const InputBorder* focusedBorder,
            const InputBorder* focusedErrorBorder,
            const InputBorder* disabledBorder,
            const InputBorder* enabledBorder,
            const InputBorder* border,
            const BoxConstraints* constraints,
            const FloatingLabelBehavior floatingLabelBehavior = FloatingLabelBehavior::AUTO,
            const FloatingLabelAlignment floatingLabelAlignment = FloatingLabelAlignment::start,
            const bool isDense = false,
            const bool isCollapsed = false,
            const bool filled = false,
            const bool alignLabelWithHint = false
        );
    private:
        // TODO remove member related to widget
        [[maybe_unused]] const TextStyle* labelStyle_;
        [[maybe_unused]] const TextStyle* floatingLabelStyle_;
        [[maybe_unused]] const TextStyle* helperStyle_;
        [[maybe_unused]] const int* helperMaxLines_;
        [[maybe_unused]] const TextStyle* hintStyle_;
        [[maybe_unused]] const Duration* hintFadeDuration_;
        [[maybe_unused]] const TextStyle* errorStyle_;
        [[maybe_unused]] const int* errorMaxLines_;
        [[maybe_unused]] const FloatingLabelBehavior floatingLabelBehavior_;
        [[maybe_unused]] const FloatingLabelAlignment floatingLabelAlignment_;
        [[maybe_unused]] const bool isDense_;
        [[maybe_unused]] const EdgeInsetsGeometry* contentPadding_;
        [[maybe_unused]] const bool isCollapsed_;
        [[maybe_unused]] const Color* iconColor_;
        [[maybe_unused]] const TextStyle* prefixStyle_;
        [[maybe_unused]] const Color* prefixIconColor_;
        [[maybe_unused]] const TextStyle* suffixStyle_;
        [[maybe_unused]] const Color* suffixIconColor_;
        [[maybe_unused]] const TextStyle* counterStyle_;
        [[maybe_unused]] const bool filled_;
        [[maybe_unused]] const Color* fillColor_;
        [[maybe_unused]] const BorderSide* activeIndicatorBorder_;
        [[maybe_unused]] const BorderSide* outlineBorder_;
        [[maybe_unused]] const Color* focusColor_;
        [[maybe_unused]] const Color* hoverColor_;
        [[maybe_unused]] const InputBorder* errorBorder_;
        [[maybe_unused]] const InputBorder* focusedBorder_;
        [[maybe_unused]] const InputBorder* focusedErrorBorder_;
        [[maybe_unused]] const InputBorder* disabledBorder_;
        [[maybe_unused]] const InputBorder* enabledBorder_;
        [[maybe_unused]] const InputBorder* border_;
        [[maybe_unused]] const bool alignLabelWithHint_;
        [[maybe_unused]] const BoxConstraints* constraints_;
    };
}


#endif // INPUT_DECORATOR_H