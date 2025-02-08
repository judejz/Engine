#include "theme_data.h"

namespace keels {
    std::shared_ptr<ThemeData> ThemeData::Create() {
        return std::make_shared<ThemeData>();
    }

    const double VisualDensity::minimumDensity = -4.0;

    const double VisualDensity::maximumDensity = 4.0;
}