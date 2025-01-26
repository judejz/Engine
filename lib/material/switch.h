#ifndef SWITCH_H
#define SWITCH_H

#include "theme_data.h"
#include "switch_theme.h"

namespace keels {
    class SwitchThemeAdaptation : public Adaptation<SwitchThemeData> {
    public:
        SwitchThemeAdaptation() = default;
    };
}

#endif // SWITCH_H