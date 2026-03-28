#ifndef TNFRONTEND_COMMONTYPES_H
#define TNFRONTEND_COMMONTYPES_H

#include <cstddef>
#include <cstdint>
#include <string>

#include "constants.h"
#include "event/event_common_types.h"
#include "pipeline/include/arkui_wrapper/native_node_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {
using NodeID = size_t;
using Color = uint32_t; // 0xARGB

enum class NodeKind : uint8_t {
    UNKNOWN = 0,
    CUSTOM_VIEW,
    IMAGE,
    LIST,
    LIST_ITEM,
    LOTTIE,
    RICH_TEXT,
    STACK,
    SWIPER,
    TEXT,
    SCROLL,
    INPUT,
    LAST_KIND,
};

// enum class PositionType : uint8_t {
//     STATIC = 0,
//     RELATIVE,
//     ABSOLUTE,
// };

// enum class FlexDirection : uint8_t {
//     COLUMN = 0,
//     COLUMNREVERSE,
//     ROW,
//     ROWREVERSE,
// };

enum class Justify : uint8_t {
    FLEX_START = 0,
    CENTER,
    FLEX_END,
    SPACE_BETWEEN,
    SPACE_AROUND,
    SPACE_EVENLY,
};

enum class Visibility : uint8_t {
    VISIBLE = 0,
    HIDDEN,
};

// enum class Align : uint8_t {
//     AUTO = 0,
//     START,
//     CENTER,
//     END,
//     STRETCH,
//     BASELINE,
//     SPACE_BETWEEN,
//     SPACE_AROUND,
// };

// enum class WrapType : uint8_t {
//     NO_WRAP = 0,
//     WRAP,
//     WRAP_REVERSE,
// };

enum class Overflow : uint8_t {
    VISIBLE = 0,
    HIDDEN,
    SCROLL,
};

enum class BackgroundClip : uint8_t {
    BORDER_BOX = 0,
    PADDING_BOX,
    CONTENT_BOX,
    TEXT,
};

enum class EdgeEffect : uint8_t {
    SPRING = 0,
    FADE,
    NONE,
};

enum class BorderStyle : uint8_t {
    SOLID = 0,
    DASHED,
    DOTTED,
};

enum class BackgroundImageKind : uint8_t {
    NONE = 0,
    PIC,
    LINEAR_GRADIENT,
    RADIAL_GRADIENT,
};

enum class LinearGradientDirection : uint8_t {
    TO_LEFT = 0,
    TO_TOP,
    TO_RIGHT,
    TO_BOTTOM,
    TO_LEFT_TOP,
    TO_LEFT_BOTTOM,
    TO_RIGHT_TOP,
    TO_RIGHT_BOTTOM,
    NONE,
    CUSTOM,
};

enum class TextAlign : uint8_t {
    START = 0,
    END,
    LEFT,
    CENTER,
    RIGHT,
    JUSTIFY,
    JUSTIFY_ALL,
};

enum class TextOverflow : uint8_t {
    CLIP = 0,
    ELLIPSIS,
    STRING,
};

enum class TextVerticalAlign : uint8_t {
    AUTO = 0,
    TOP,
    MIDDLE,
    BOTTOM,
};

enum class FontWeight : uint8_t {
    BOLD = 0,
    SEMIBOLD,
    MEDIUM,
    LIGHTER,
    HEAVY,
    NORMAL,
    UNSET,
};

enum class FontStyle : uint8_t {
    NORMAL = 0,
    ITALIC,
};

/**
 * pic - picture params
 * colors, stops - gradient common params
 * direction, angle - linear gradient specific params
 * centerX, centerY - radial gradient specific params
 */
struct BackgroundImage {
    BackgroundImageKind kind = BackgroundImageKind::NONE;
    LinearGradientDirection direction = LinearGradientDirection::NONE;
    float angle = 0;
    // float centerX; // [TODO] radial
    // float centerY; // [TODO] radial
    std::string src = "";
    std::vector<Color> colors;
    std::vector<float> stops;

    bool operator==(const BackgroundImage& newItem) const
    {
        if (kind != newItem.kind) {
            return false;
        }
        switch (kind) {
            case BackgroundImageKind::PIC: {
                return src == newItem.src;
            }
            case BackgroundImageKind::LINEAR_GRADIENT:
                return colors == newItem.colors && stops == newItem.stops && direction == newItem.direction &&
                       angle == newItem.angle;
            case BackgroundImageKind::RADIAL_GRADIENT:
            default:
                return true;
        }
    }

    bool operator!=(const BackgroundImage& newItem) const
    {
        return !operator==(newItem);
    }
};

// Enumeration for 4x4 homogeneous transformation matrix indices (row-major storage)
// Applicable to 2D/3D UI transform operations (scale/rotate/translate/shear/perspective)
enum class TransformMatrixIdx : size_t {
    // ==================== 2D Core Transformation Zone (Most Frequently Used) ====================
    // Row 1, Column 1: X-axis scale/rotation core component (M11, alias: ScaleX/RotateX)
    M11 = 0,
    // Row 1, Column 2: X-axis shear/rotation Y component (M12, alias: ShearX/RotateY)
    M12 = 1,
    // Row 1, Column 3: Z-axis depth component (M13, unused in 2D UI scenarios)
    M13 = 2,
    // Row 1, Column 4: Reserved field (M14, fixed to 0 in 2D UI)
    M14 = 3,

    // Row 2, Column 1: Y-axis shear/rotation X component (M21, alias: ShearY/RotateX)
    M21 = 4,
    // Row 2, Column 2: Y-axis scale/rotation core component (M22, alias: ScaleY/RotateY)
    M22 = 5,
    // Row 2, Column 3: Z-axis depth component (M23, unused in 2D UI scenarios)
    M23 = 6,
    // Row 2, Column 4: Reserved field (M24, fixed to 0 in 2D UI)
    M24 = 7,

    // ==================== 3D Depth Zone (Rarely Used in 2D UI) ====================
    // Row 3, Column 1: Z-axis transformation component (M31, for 3D depth manipulation)
    M31 = 8,
    // Row 3, Column 2: Z-axis transformation component (M32, for 3D depth manipulation)
    M32 = 9,
    // Row 3, Column 3: Z-axis scale/depth core (M33, fixed to 1 in 2D UI)
    M33 = 10,
    // Row 3, Column 4: Reserved field (M34, fixed to 0 in 2D UI)
    M34 = 11,

    // ==================== Translation Zone (High-Frequency in UI Scenarios) ====================
    // Row 4, Column 1: X-axis translation (M41, alias: TranslateX, unit: pixel/logical unit)
    M41 = 12,
    // Row 4, Column 2: Y-axis translation (M42, alias: TranslateY, unit: pixel/logical unit)
    M42 = 13,
    // Row 4, Column 3: Z-axis translation (M43, fixed to 0 in 2D UI)
    M43 = 14,

    // ==================== Homogeneous Term (Matrix Validity) ====================
    // Row 4, Column 4: Homogeneous term (M44, fixed to 1 in 2D UI to ensure matrix validity)
    M44 = 15
};

struct TransformOrigin {
    float x = NAN;   // vp x
    float y = NAN;   // vp y
    float z = NAN;   // vp z
    float px = 0.5f; // percent x
    float py = 0.5f; // percent y
    float pz = NAN;  // percent z
};

struct Style {
    // default unit: vp
    // [TODO] remove useless style
    // float width = NAN;
    // float height = NAN;
    // float minWidth = NAN;
    // float minHeight = NAN;
    // float maxWidth = NAN;
    // float maxHeight = NAN;
    float marginLeft = NAN;
    float marginTop = NAN;
    float marginRight = NAN;
    float marginBottom = NAN;
    // float paddingLeft = NAN;
    // float paddingTop = NAN;
    // float paddingRight = NAN;
    // float paddingBottom = NAN;
    // float positionLeft = NAN;
    // float positionTop = NAN;
    // float positionRight = NAN;
    // float positionBottom = NAN;
    // float flexBasis = NAN;
    float borderTopWidth = NAN;
    float borderRightWidth = NAN;
    float borderBottomWidth = NAN;
    float borderLeftWidth = NAN;
    float aspectRatio = NAN;
    /* [TODO] remove
        // float flexShrink = 1.0f;
        // float flexGrow = NAN;
    */
    float opacity = NAN;
    /* [TODO] remove
        // PositionType positionType = PositionType::RELATIVE;
        // FlexDirection flexDirection = FlexDirection::ROW;
    */
    Justify justifyContent = Justify::FLEX_START;
    Visibility visibility = Visibility::VISIBLE;
    Color borderTopColor = 0;
    Color borderRightColor = 0;
    Color borderBottomColor = 0;
    Color borderLeftColor = 0;
    float borderTopLeftRadius = NAN;
    float borderTopRightRadius = NAN;
    float borderBottomRightRadius = NAN;
    float borderBottomLeftRadius = NAN;
    BorderStyle borderTopStyle = BorderStyle::SOLID;
    BorderStyle borderRightStyle = BorderStyle::SOLID;
    BorderStyle borderBottomStyle = BorderStyle::SOLID;
    BorderStyle borderLeftStyle = BorderStyle::SOLID;
    /* [TODO] remove
        // Align alignItems = Align::STRETCH;
        // Align alignContent = Align::AUTO;
        // WrapType flexWrap = WrapType::NO_WRAP;
        // Align alignSelf = Align::AUTO;
    */
    Overflow overflow = Overflow::HIDDEN;
    BackgroundClip backgroundClip = BackgroundClip::PADDING_BOX;
    Color backgroundColor = 0;
    BackgroundImage backgroundImage {};
    std::array<float, TRANSFORM_ARRAY_SIZE> transform;
    TransformOrigin transformOrigin {};
    /* [TODO] remove
        // std::shared_ptr<TransformDetail> transformDetail;
    */
    float blur = NAN;
    int zIndex = 0;
};

struct TextStyle {
    FontWeight fontWeight = FontWeight::NORMAL;
    FontStyle fontStyle = FontStyle::NORMAL;
    TextAlign textAlign = TextAlign::LEFT;
    TextOverflow textOverflow = TextOverflow::CLIP;
    TextVerticalAlign textVerticalAlign = TextVerticalAlign::AUTO;
    Color color = DEFAULT_FONT_COLOR;
    float fontSize = NAN;
    float lineHeight = NAN;
    std::string fontFamily = "";
    bool operator==(const TextStyle& other) const
    {
        return fontWeight == other.fontWeight && textAlign == other.textAlign && textOverflow == other.textOverflow &&
               textVerticalAlign == other.textVerticalAlign && color == other.color &&
               ((std::isnan(fontSize) && std::isnan(other.fontSize)) || fontSize == other.fontSize) &&
               ((std::isnan(lineHeight) && std::isnan(other.lineHeight)) || lineHeight == other.lineHeight) &&
               fontFamily == other.fontFamily && fontStyle == other.fontStyle;
    }
};

struct Layout {
    float width = NAN;
    float height = NAN;
    float left = NAN;
    float top = NAN;
    float paddingTop = NAN;
    float paddingRight = NAN;
    float paddingBottom = NAN;
    float paddingLeft = NAN;
};

enum class PointerEvents : uint8_t {
    AUTO = 0,
    NONE,
};

enum class AccessibilityMode : uint8_t {
    AUTO = 0,
    ENABLED,
    DISABLED,
    DISABLED_FOR_DESCENDANTS,
};

enum class AccessibilityRole : uint8_t {
    NONE = 0,
    BUTTON,
    IMAGE,
    SCROLL_VIEW,
};

struct CommonAttributes {
    PointerEvents pointerEvents = PointerEvents::AUTO;
    AccessibilityMode mode = AccessibilityMode::AUTO;
    AccessibilityRole role = AccessibilityRole::NONE;
    std::string accessibilityText = "";
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_COMMONTYPES_H