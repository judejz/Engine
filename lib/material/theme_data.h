#ifndef THEME_DATA_H
#define THEME_DATA_H

#include <cassert>
#include <memory>
#include <optional>
#include <vector>
#include <any>

namespace keels {
    template <typename T>
    class Adaptation {
    public:
         Adaptation() = default;
         virtual ~Adaptation() = default;
    };

    // abstract
    template <typename T>
    class ThemeExtension {
    public:
        ThemeExtension() = default;

        virtual ~ThemeExtension() = 0;
    };

    enum class MaterialTapTargetSize {
      /// Expands the minimum tap target size to 48px by 48px.
      ///
      /// This is the default value of [ThemeData.materialTapTargetSize] and the
      /// recommended size to conform to Android accessibility scanner
      /// recommendations.
      padded,

      /// Shrinks the tap target size to the minimum provided by the Material
      /// specification.
      shrinkWrap,
    };

    // TODO  with Diagnosticable
    // immutable
    class ThemeData {
    public:
        ThemeData() = default;
        static std::shared_ptr<ThemeData> Create();
    };

    // TODO  with Diagnosticable
    // immutable
    class VisualDensity {
    public:
        constexpr VisualDensity(const double& horizontal, const double& vertical) :
            horizontal_(horizontal), vertical_(vertical) {
            assert(vertical <= maximumDensity);
            assert(vertical <= maximumDensity);
            assert(vertical >= minimumDensity);
            assert(horizontal <= maximumDensity);
            assert(horizontal >= minimumDensity);
        }

        static const double minimumDensity;

        static const double maximumDensity;
    private:
        [[maybe_unused]] const double horizontal_;

        [[maybe_unused]] const double vertical_;
    };
}

#endif // THEME_DATA_H