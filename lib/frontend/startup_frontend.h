#ifndef STARTUP_FRONTEND_H
#define STARTUP_FRONTEND_H

// #include <stdint.h>
// #include <string>
// #include <unordered_map>

// #include "base/utils/utf_helper.h"
// #include "core/components_ng/base/frame_node.h"
// #include "core/components_ng/base/ui_node.h"
// #include "core/components_ng/pattern/button/button_layout_property.h"
// #include "core/components_ng/pattern/custom/custom_node.h"
// #include "core/components_ng/pattern/image/image_layout_property.h"
// #include "core/components_ng/pattern/text/text_layout_property.h"
// #include "core/components_ng/pattern/divider/divider_layout_property.h"
// #include "core/components_ng/pattern/linear_layout/linear_layout_property.h"
// #include "core/components_ng/syntax/if_else_node.h"
// #include "core/components_ng/syntax/lazy_for_each_node.h"
// #include "core/components_v2/inspector/inspector_constants.h"
// #include "core/pipeline/base/element_register.h"

// using namespace OHOS::Ace;
// using namespace OHOS::Ace::NG;

#define KEELS_EXPORT extern "C" __attribute__((visibility("default"))) __attribute__((used))

namespace keels {
KEELS_EXPORT void StartupFrontend();
} // namespace keels

#endif // STARTUP_FRONTEND_H