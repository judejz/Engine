#ifndef FLUTTER_LIB_RENDERING_DEBUG_H_
#define FLUTTER_LIB_RENDERING_DEBUG_H_

#include "flutter/lib/painting/colors.h"

namespace keels {
// [TODO] : HSVColor暂时没有fromAHSV静态方法
const HSVColor _kDebugDefaultRepaintColor = HSVColor(0.4, 60.0, 1.0, 1.0);

/// Overlay a rotating set of colors when repainting text in debug mode.
bool debugRepaintTextRainbowEnabled = false;

/// The current color to overlay when repainting a layer.
///
/// This is used by painting debug code that implements
/// [debugRepaintRainbowEnabled] or [debugRepaintTextRainbowEnabled].
///
/// The value is incremented by [RenderView.compositeFrame] if either of those
/// flags is enabled.
HSVColor debugCurrentRepaintColor = _kDebugDefaultRepaintColor;

} // namespace keels
#endif // FLUTTER_LIB_RENDERING_DEBUG_H_