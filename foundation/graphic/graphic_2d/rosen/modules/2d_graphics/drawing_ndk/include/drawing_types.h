/*
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef KEELS_C_INCLUDE_DRAWING_TYPES_H
#define KEELS_C_INCLUDE_DRAWING_TYPES_H

/**
 * @addtogroup Drawing
 * @{
 *
 * @brief Provides functions such as 2D graphics rendering, text drawing, and image display.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 *
 * @since 8
 * @version 1.0
 */

/**
 * @file drawing_types.h
 *
 * @brief Declares the data types for drawing 2D graphics, including the canvas, brush, pen, bitmap, and path.
 *
 * @since 8
 * @version 1.0
 */

#include <stdint.h>
#include <stddef.h>

#define KEELS_DRAWING_EXPORT __attribute__((visibility("default")))

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines a rectangular canvas on which various shapes, images,
 * and texts can be drawn by using the brush and pen.
 *
 * @since 8
 * @version 1.0
 */
typedef struct Keels_Drawing_Canvas Keels_Drawing_Canvas;

/**
 * @brief Defines a pen, which is used to describe the style and color to outline a shape.
 *
 * @since 8
 * @version 1.0
 */
typedef struct Keels_Drawing_Pen Keels_Drawing_Pen;

/**
 * @brief Defines a region, which is used to represent an enclosed area on the canvas layer.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_Region Keels_Drawing_Region;

/**
 * @brief Defines as a brush, which is used to describe the style and color to fill in a shape.
 *
 * @since 8
 * @version 1.0
 */
typedef struct Keels_Drawing_Brush Keels_Drawing_Brush;

/**
 * @brief Defines a path, which is used to customize various shapes.
 *
 * @since 8
 * @version 1.0
 */
typedef struct Keels_Drawing_Path Keels_Drawing_Path;

/**
 * @brief Defines a bitmap, which is a memory that contains the pixel data of a shape.
 *
 * @since 8
 * @version 1.0
 */
typedef struct Keels_Drawing_Bitmap Keels_Drawing_Bitmap;

/**
 * @brief Defines a point, which is used to describe the coordinate point.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_Point Keels_Drawing_Point;

/**
 * @brief Define color space to determine color information.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_ColorSpace Keels_Drawing_ColorSpace;

/**
 * @brief Defines a pixelmap, which is used to wrap real pixelmap supported by image framework.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_PixelMap Keels_Drawing_PixelMap;

/**
 * @brief Defines a point of 2d.
 *
 * @since 12
 * @version 1.0
 */
typedef struct {
    float x;
    float y;
} Keels_Drawing_Point2D;

/**
 * @brief Defines a corner radii, which is on x-axis and y-axis.
 *
 * @since 12
 * @version 1.0
 */
typedef Keels_Drawing_Point2D Keels_Drawing_Corner_Radii;

/**
 * @brief Defines a point of 3d, which is used to describe the coordinate point.
 *
 * @since 12
 * @version 1.0
 */
typedef struct {
    float x;
    float y;
    float z;
} Keels_Drawing_Point3D;

/**
 * @brief Defines a pathEffect, which is used to affects stroked paths.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_PathEffect Keels_Drawing_PathEffect;

/**
 * @brief Defines a rect, which is used to describe the rectangle.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_Rect Keels_Drawing_Rect;

/**
 * @brief Defines a roundRect, which is used to describe the round rectangle.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_RoundRect Keels_Drawing_RoundRect;

/**
 * @brief Defines a matrix, which is used to describe the transforming coordinates.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_Matrix Keels_Drawing_Matrix;

/**
 * @brief Defines a shaderEffect, which is used to describe the source color(s) for what is being drawn.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_ShaderEffect Keels_Drawing_ShaderEffect;

/**
 * @brief Defines a shadowLayer, which is used to draw shaded parts.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_ShadowLayer Keels_Drawing_ShadowLayer;

/**
 * @brief Defines a filter, which is used to store maskFilter, colorFilter and imageFilter.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_Filter Keels_Drawing_Filter;

/**
 * @brief Defines a maskFilter, which is used to perform transformations on the mask before drawing it.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_MaskFilter Keels_Drawing_MaskFilter;

/**
 * @brief Defines a colorFilter, which is called a color and returns a new color.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_ColorFilter Keels_Drawing_ColorFilter;

/**
 * @brief Defines a font, which is used to describe the font.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_Font Keels_Drawing_Font;

/**
 * @brief Defines a memoryStream, which is used to describe the memory stream.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_MemoryStream Keels_Drawing_MemoryStream;

/**
 * @brief Defines a typeface, which is used to describe the typeface.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_Typeface Keels_Drawing_Typeface;

/**
 * @brief Defines a textBlob, which combines multiple text runs into an immutable container.
 * Each text run consists of glyphs and positions.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_TextBlob Keels_Drawing_TextBlob;

/**
 * @brief Defines a image, which is used to describe a two dimensional array of pixels to draw.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_Image Keels_Drawing_Image;

/**
 * @brief Defines a image filter, which is used to operate on all the color bits of pixels that make up an image.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_ImageFilter Keels_Drawing_ImageFilter;

/**
 * @brief Defines a sampling options, which is used to describe the sampling mode.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_SamplingOptions Keels_Drawing_SamplingOptions;

/**
 * @brief Defines a textBlobBuilder, which is used to build the textBlob.
 *
 * @since 11
 * @version 1.0
 */
typedef struct Keels_Drawing_TextBlobBuilder Keels_Drawing_TextBlobBuilder;

/**
 * @brief Defines a GPU context, which is used to describe the GPU backend context.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_GpuContext Keels_Drawing_GpuContext;

/**
 * @brief Defines a surface, which is used to manage the pixels that a canvas draws into.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_Surface Keels_Drawing_Surface;

/**
 * @brief Enumerates storage formats of bitmap pixels.
 *
 * @since 8
 * @version 1.0
 */
typedef enum {
    /** Unknown format. */
    KEELS_COLOR_FORMAT_UNKNOWN,
    /** Each pixel is represented by 8 bits, which together indicate alpha. */
    KEELS_COLOR_FORMAT_ALPHA_8,
    /**
     * Each pixel is represented by 16 bits. From the most significant bit to the least significant bit,
     * the first 5 bits indicate red, the subsequent 6 bits indicate green, and the last 5 bits indicate blue.
     */
    KEELS_COLOR_FORMAT_RGB_565,
    /**
     * Each pixel is represented by 16 bits. From the most significant bit to the least significant bit,
     * every 4 bits indicate alpha, red, green, and blue, respectively.
     */
    KEELS_COLOR_FORMAT_ARGB_4444,
    /**
     * Each pixel is represented by 32 bits. From the most significant bit to the least significant bit,
     * every 8 bits indicate alpha, red, green, and blue, respectively.
     */
    KEELS_COLOR_FORMAT_RGBA_8888,
    /**
     * Each pixel is represented by 32 bits. From the most significant bit to the least significant bit,
     * every 8 bits indicate blue, green, red, and alpha, respectively.
     */
    KEELS_COLOR_FORMAT_BGRA_8888
} Keels_Drawing_ColorFormat;

/**
 * @brief Enumerates alpha formats of bitmap pixels.
 *
 * @since 8
 * @version 1.0
 */
typedef enum {
    /** Unknown format. */
    KEELS_ALPHA_FORMAT_UNKNOWN,
    /** The bitmap does not have the alpha component. */
    KEELS_ALPHA_FORMAT_OPAQUE,
    /** The color component of each pixel is premultiplied by the alpha component. */
    KEELS_ALPHA_FORMAT_PREMUL,
    /** The color component of each pixel is not premultiplied by the alpha component. */
    KEELS_ALPHA_FORMAT_UNPREMUL
} Keels_Drawing_AlphaFormat;

/**
 * @brief The blending operation generates a new color for the two colors (source, destination).
 * These operations are the same on the 4 color channels: red, green, blue, alpha.
 * For these, we use alpha channel as an example, rather than naming each channel individually.
 *
 * For brevity, we use the following abbreviations.
 * s  : source
 * d  : destination
 * sa : source alpha
 * da : destination alpha
 *
 * Results are abbreviated
 * r  : if all 4 channels are computed in the same manner
 * ra : result alpha channel
 * rc : result "color": red, green, blue channels
 *
 * @since 11
 * @version 1.0
 */
typedef enum {
    /** r = 0. */
    KEELS_BLEND_MODE_CLEAR,
    /** r = s. */
    KEELS_BLEND_MODE_SRC,
    /** r = d. */
    KEELS_BLEND_MODE_DST,
    /** r = s + (1-sa)*d. */
    KEELS_BLEND_MODE_SRC_OVER,
    /** r = d + (1-da)*s. */
    KEELS_BLEND_MODE_DST_OVER,
    /** r = s * da. */
    KEELS_BLEND_MODE_SRC_IN,
    /** r = d * sa. */
    KEELS_BLEND_MODE_DST_IN,
    /** r = s * (1-da). */
    KEELS_BLEND_MODE_SRC_OUT,
    /** r = d * (1-sa). */
    KEELS_BLEND_MODE_DST_OUT,
    /** r = s*da + d*(1-sa). */
    KEELS_BLEND_MODE_SRC_ATOP,
    /** r = d*sa + s*(1-da). */
    KEELS_BLEND_MODE_DST_ATOP,
    /** r = s*(1-da) + d*(1-sa). */
    KEELS_BLEND_MODE_XOR,
    /** r = min(s + d, 1). */
    KEELS_BLEND_MODE_PLUS,
    /** r = s*d. */
    KEELS_BLEND_MODE_MODULATE,
    /** r = s + d - s*d. */
    KEELS_BLEND_MODE_SCREEN,
    /** multiply or screen, depending on destination. */
    KEELS_BLEND_MODE_OVERLAY,
    /** rc = s + d - max(s*da, d*sa), ra = s + (1-sa)*d. */
    KEELS_BLEND_MODE_DARKEN,
    /** rc = s + d - min(s*da, d*sa), ra = s + (1-sa)*d. */
    KEELS_BLEND_MODE_LIGHTEN,
    /** brighten destination to reflect source. */
    KEELS_BLEND_MODE_COLOR_DODGE,
    /** darken destination to reflect source. */
    KEELS_BLEND_MODE_COLOR_BURN,
    /** multiply or screen, depending on source. */
    KEELS_BLEND_MODE_HARD_LIGHT,
    /** lighten or darken, depending on source. */
    KEELS_BLEND_MODE_SOFT_LIGHT,
    /** rc = s + d - 2*(min(s*da, d*sa)), ra = s + (1-sa)*d. */
    KEELS_BLEND_MODE_DIFFERENCE,
    /** rc = s + d - two(s*d), ra = s + (1-sa)*d. */
    KEELS_BLEND_MODE_EXCLUSION,
    /** r = s*(1-da) + d*(1-sa) + s*d. */
    KEELS_BLEND_MODE_MULTIPLY,
    /** hue of source with saturation and luminosity of destination. */
    KEELS_BLEND_MODE_HUE,
    /** saturation of source with hue and luminosity of destination. */
    KEELS_BLEND_MODE_SATURATION,
    /** hue and saturation of source with luminosity of destination. */
    KEELS_BLEND_MODE_COLOR,
    /** luminosity of source with hue and saturation of destination. */
    KEELS_BLEND_MODE_LUMINOSITY,
} Keels_Drawing_BlendMode;

/**
 * @brief Defines image info struct.
 *
 * @since 12
 * @version 1.0
 */
typedef struct {
    /** storage for width of image */
    int32_t width;
    /** storage for height of image */
    int32_t height;
    /** storage for color formats */
    Keels_Drawing_ColorFormat colorType;
    /** storage for alpha formats */
    Keels_Drawing_AlphaFormat alphaType;
} Keels_Drawing_Image_Info;

/**
 * @brief Defines rectstyle info struct.
 *
 * @since 12
 * @version 1.0
 */
typedef struct {
    /** color of rectstyle */
    uint32_t color;
    /** radius in left top of rectstyle */
    double leftTopRadius;
    /** radius in right top of rectstyle */
    double rightTopRadius;
    /** radius in right bottom of rectstyle */
    double rightBottomRadius;
    /** radius in left bottom of rectstyle */
    double leftBottomRadius;
} Keels_Drawing_RectStyle_Info;

/**
 * @brief Enumerates text encoding types.
 * @since 12
 * @version 1.0
 */
typedef enum {
    /** uses bytes to represent UTF-8 or ASCII */
    KEELS_TEXT_ENCODING_UTF8,
    /** uses two byte words to represent most of Unicode */
    KEELS_TEXT_ENCODING_UTF16,
    /** uses four byte words to represent all of Unicode */
    KEELS_TEXT_ENCODING_UTF32,
    /** uses two byte words to represent glyph indices */
    KEELS_TEXT_ENCODING_GLYPH_ID,
} Keels_Drawing_TextEncoding;

/**
 * @brief Defines a Keels_Drawing_FontMgr, which is used to manage font family.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_FontMgr Keels_Drawing_FontMgr;

/**
 * @brief Defines a Keels_Drawing_FontStyleSet, which is used to manage font style.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_FontStyleSet Keels_Drawing_FontStyleSet;

#ifdef __cplusplus
}
#endif
/** @} */
#endif
