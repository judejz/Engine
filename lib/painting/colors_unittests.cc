#include "colors.h"
#include <gtest/gtest.h>
#include <limits>

namespace keels {

    const double _doubleColorPrecision = 0.01;

    // Helper function for approximate comparison of doubles
    bool approxEqual(double a, double b, double tolerance = _doubleColorPrecision) {
        return std::abs(a - b) <= tolerance;
    }

    // Helper function for approximate comparison of HSVColors
    bool approxEqual(const HSVColor& a, const HSVColor& b, double tolerance = _doubleColorPrecision) {
        return approxEqual(a.alpha, b.alpha, tolerance) &&
            approxEqual(a.hue, b.hue, tolerance) &&
            approxEqual(a.saturation, b.saturation, tolerance) &&
            approxEqual(a.value, b.value, tolerance);
    }

    // Helper function for approximate comparison of HSLColors
    bool approxEqual(const HSLColor& a, const HSLColor& b, double tolerance = _doubleColorPrecision) {
        return approxEqual(a.alpha, b.alpha, tolerance) &&
            approxEqual(a.hue, b.hue, tolerance) &&
            approxEqual(a.saturation, b.saturation, tolerance) &&
            approxEqual(a.lightness, b.lightness, tolerance);
    }

    TEST(HSVColorTest, ControlTest) {
        const HSVColor color(0.7, 28.0, 0.3, 0.6);

        EXPECT_EQ(color, HSVColor(0.7, 28.0, 0.3, 0.6));

        EXPECT_EQ(color.withAlpha(0.8), HSVColor(0.8, 28.0, 0.3, 0.6));
        EXPECT_EQ(color.withHue(123.0), HSVColor(0.7, 123.0, 0.3, 0.6));
        EXPECT_EQ(color.withSaturation(0.9), HSVColor(0.7, 28.0, 0.9, 0.6));
        EXPECT_EQ(color.withValue(0.1), HSVColor(0.7, 28.0, 0.3, 0.1));

        EXPECT_EQ(color.toColor(), Color(0xb399816b));
        
        HSVColor hslColor(0.3, 128.0, 0.7, 0.2);
        std::optional<HSVColor> result = HSVColor::lerp(&color, &hslColor, 0.25);
        EXPECT_TRUE(result.has_value());
        EXPECT_TRUE(approxEqual(result->alpha, 0.6));
        EXPECT_TRUE(approxEqual(result->hue, 53.0));
        EXPECT_TRUE(result->saturation > 0.3999);
        EXPECT_TRUE(result->saturation < 0.4001);
        EXPECT_TRUE(approxEqual(result->value, 0.5));
    }

    TEST(HSVColorTest, HueSweepTest) {
        std::vector<Color> output;
        for (double hue = 0.0; hue <= 360.0; hue += 36.0) {
            const HSVColor hsvColor(1.0, hue, 1.0, 1.0);
            const Color color = hsvColor.toColor();
            output.push_back(color);
            if (hue != 360.0) {
                // Check that it's reversible.
                auto hsvColor2 = HSVColor::fromColor(color);
                auto isEqual = approxEqual(hsvColor2, hsvColor);
                EXPECT_TRUE(isEqual);
            }
        }
        std::vector<Color> expectedColors = {
          Color(0xffff0000),
          Color(0xffff9900),
          Color(0xffccff00),
          Color(0xff33ff00),
          Color(0xff00ff66),
          Color(0xff00ffff),
          Color(0xff0066ff),
          Color(0xff3300ff),
          Color(0xffcc00ff),
          Color(0xffff0099),
          Color(0xffff0000),
        };
        EXPECT_EQ(output, expectedColors);
    }

    TEST(HSVColorTest, SaturationSweepTest) {
        std::vector<Color> output;
        for (double saturation = 0.0; saturation < 1.0; saturation += 0.1) {
            const HSVColor hsvColor(1.0, 0.0, saturation, 1.0);
            const Color color = hsvColor.toColor();
            output.push_back(color);
            // Check that it's reversible.
            EXPECT_TRUE(approxEqual(HSVColor::fromColor(color), hsvColor));
        }
        std::vector<Color> expectedColors = {
          Color(0xffffffff),
          Color(0xffffe6e6),
          Color(0xffffcccc),
          Color(0xffffb3b3),
          Color(0xffff9999),
          Color(0xffff8080),
          Color(0xffff6666),
          Color(0xffff4d4d),
          Color(0xffff3333),
          Color(0xffff1a1a),
          Color(0xffff0000)
        };

        EXPECT_EQ(output.size(), expectedColors.size());
        for(size_t i=0; i< output.size(); ++i){
            EXPECT_EQ(output[i], expectedColors[i]);
        }

    }

    TEST(HSVColorTest, ValueSweepTest) {
        std::vector<Color> output;
        for (double value = 0.0; value < 1.0; value += 0.1) {
            const HSVColor hsvColor(1.0, 0.0, 1.0, value);
            const Color color = hsvColor.toColor();
            output.push_back(color);
            if (value >= _doubleColorPrecision && value <= (1.0 - _doubleColorPrecision)) {
                EXPECT_TRUE(approxEqual(HSVColor::fromColor(color), hsvColor));
            }
        }
        std::vector<Color> expectedColors = {
          Color(0xff000000),
          Color(0xff1a0000),
          Color(0xff330000),
          Color(0xff4d0000),
          Color(0xff660000),
          Color(0xff800000),
          Color(0xff990000),
          Color(0xffb30000),
          Color(0xffcc0000),
          Color(0xffe50000),
          Color(0xffff0000)
        };

        EXPECT_EQ(output.size(), expectedColors.size());
         for(size_t i=0; i< output.size(); ++i){
            EXPECT_EQ(output[i], expectedColors[i]);
        }
    }

    TEST(HSVColorTest, LerpIdenticalAB) {
        EXPECT_EQ(HSVColor::lerp(nullptr, nullptr, 0), std::nullopt);
        const HSVColor color(1.0, 0.0, 1.0, 1.0);
        EXPECT_EQ(HSVColor::lerp(&color, &color, 0.5), color);
    }

     TEST(HSVColorTest, LerpHueCorrectly) {
        std::vector<Color> output;
        const HSVColor startColor(1.0, 0.0, 1.0, 1.0);
        const HSVColor endColor(1.0, 360.0, 1.0, 1.0);

        for (double t = -0.5; t < 1.5; t += 0.1) {
            output.push_back(HSVColor::lerp(&startColor, &endColor, t).value().toColor());
        }
        std::vector<Color> expectedColors = {
            Color(0xff00ffff),
            Color(0xff0066ff),
            Color(0xff3300ff),
            Color(0xffcc00ff),
            Color(0xffff0099),
            Color(0xffff0000),
            Color(0xffff9900),
            Color(0xffccff00),
            Color(0xff33ff00),
            Color(0xff00ff66),
            Color(0xff00ffff),
            Color(0xff0066ff),
            Color(0xff3300ff),
            Color(0xffcc00ff),
            Color(0xffff0099),
            Color(0xffff0000),
            Color(0xffff9900),
            Color(0xffccff00),
            Color(0xff33ff00),
            Color(0xff00ff66),
        };
        EXPECT_EQ(output.size(), expectedColors.size());
        for(size_t i = 0; i < output.size(); i++)
        {
            EXPECT_EQ(output[i], expectedColors[i]);
        }

    }

    TEST(HSVColorTest, LerpSaturationCorrectly) {
        std::vector<Color> output;
        const HSVColor startColor(1.0, 0.0, 0.0, 1.0);
        const HSVColor endColor(1.0, 0.0, 1.0, 1.0);

        for (double t = -0.1; t < 1.1; t += 0.1) {
            output.push_back(HSVColor::lerp(&startColor, &endColor, t).value().toColor());
        }
        std::vector<Color> expectedColors = {
          Color(0xffffffff),
          Color(0xffffffff),
          Color(0xffffe6e6),
          Color(0xffffcccc),
          Color(0xffffb3b3),
          Color(0xffff9999),
          Color(0xffff8080),
          Color(0xffff6666),
          Color(0xffff4d4d),
          Color(0xffff3333),
          Color(0xffff1a1a),
          Color(0xffff0000),
          Color(0xffff0000)
        };

         EXPECT_EQ(output.size(), expectedColors.size());
        for(size_t i = 0; i < output.size(); i++)
        {
            EXPECT_EQ(output[i], expectedColors[i]);
        }
    }

     TEST(HSVColorTest, LerpValueCorrectly) {
        std::vector<Color> output;
        const HSVColor startColor(1.0, 0.0, 1.0, 0.0);
        const HSVColor endColor(1.0, 0.0, 1.0, 1.0);

        for (double t = -0.1; t < 1.1; t += 0.1) {
            output.push_back(HSVColor::lerp(&startColor, &endColor, t).value().toColor());
        }
        std::vector<Color> expectedColors = {
          Color(0xff000000),
          Color(0xff000000),
          Color(0xff1a0000),
          Color(0xff330000),
          Color(0xff4d0000),
          Color(0xff660000),
          Color(0xff800000),
          Color(0xff990000),
          Color(0xffb30000),
          Color(0xffcc0000),
          Color(0xffe50000),
          Color(0xffff0000),
          Color(0xffff0000)
        };
         EXPECT_EQ(output.size(), expectedColors.size());
        for(size_t i = 0; i < output.size(); i++)
        {
            EXPECT_EQ(output[i], expectedColors[i]);
        }
    }

    TEST(HSLColorTest, ControlTest) {
        const HSLColor color(0.7, 28.0, 0.3, 0.6);

        EXPECT_EQ(color, HSLColor(0.7, 28.0, 0.3, 0.6));

        EXPECT_EQ(color.withAlpha(0.8), HSLColor(0.8, 28.0, 0.3, 0.6));
        EXPECT_EQ(color.withHue(123.0), HSLColor(0.7, 123.0, 0.3, 0.6));
        EXPECT_EQ(color.withSaturation(0.9), HSLColor(0.7, 28.0, 0.9, 0.6));
        EXPECT_EQ(color.withLightness(0.1), HSLColor(0.7, 28.0, 0.3, 0.1));

        EXPECT_EQ(color.toColor(), Color(0xb3b8977a));
        HSLColor color1(0.3, 128.0, 0.7, 0.2);
        std::optional<HSLColor> result = HSLColor::lerp(&color, &color1, 0.25);
        EXPECT_TRUE(result.has_value());
        EXPECT_TRUE(approxEqual(result->alpha, 0.6));
        EXPECT_TRUE(approxEqual(result->hue, 53.0));
        EXPECT_TRUE(result->saturation > 0.3999);
        EXPECT_TRUE(result->saturation < 0.4001);
        EXPECT_TRUE(approxEqual(result->lightness, 0.5));
    }

    TEST(HSLColorTest, HueSweepTest) {
        std::vector<Color> output;
        for (double hue = 0.0; hue <= 360.0; hue += 36.0) {
            const HSLColor hslColor(1.0, hue, 0.5, 0.5);
            const Color color = hslColor.toColor();
            auto hslColor1 = HSLColor::fromColor(color);
            output.push_back(color);
            if (hue != 360.0) {
                // Check that it's reversible.
                bool isEqual= approxEqual(hslColor1, hslColor);
                EXPECT_TRUE(isEqual);
            }
        }
        std::vector<Color> expectedColors = {
          Color(0xffbf4040),
          Color(0xffbf8c40),
          Color(0xffa6bf40),
          Color(0xff59bf40),
          Color(0xff40bf73),
          Color(0xff40bfbf),
          Color(0xff4073bf),
          Color(0xff5940bf),
          Color(0xffa640bf),
          Color(0xffbf408c),
          Color(0xffbf4040)
        };
         EXPECT_EQ(output.size(), expectedColors.size());
        for(size_t i = 0; i < output.size(); i++)
        {
            EXPECT_EQ(output[i], expectedColors[i]);
        }
    }

    TEST(HSLColorTest, SaturationSweepTest) {
        std::vector<Color> output;
        for (double saturation = 0.0; saturation < 1.0; saturation += 0.1) {
            const HSLColor hslColor(1.0, 0.0, saturation, 0.5);
            const Color color = hslColor.toColor();
            output.push_back(color);
            // Check that it's reversible.
            EXPECT_TRUE(approxEqual(HSLColor::fromColor(color), hslColor));
        }
        std::vector<Color> expectedColors = {
          Color(0xff808080),
          Color(0xff8c7373),
          Color(0xff996666),
          Color(0xffa65959),
          Color(0xffb34d4d),
          Color(0xffbf4040),
          Color(0xffcc3333),
          Color(0xffd92626),
          Color(0xffe51a1a),
          Color(0xfff20d0d),
          Color(0xffff0000)
        };
        EXPECT_EQ(output.size(), expectedColors.size());
        for(size_t i = 0; i < output.size(); i++)
        {
            EXPECT_EQ(output[i], expectedColors[i]);
        }
    }

    TEST(HSLColorTest, LightnessSweepTest) {
        std::vector<Color> output;
                for (double lightness = 0.0; lightness < 1.0; lightness += 0.1) {
            const HSLColor hslColor(1.0, 0.0, 0.5, lightness);
            const Color color = hslColor.toColor();
            output.push_back(color);
            // Check that it's reversible. Discontinuities at the ends for saturation,
            // so we skip those.
            if (lightness >= _doubleColorPrecision && lightness <= (1.0 - _doubleColorPrecision)) {
                EXPECT_TRUE(approxEqual(HSLColor::fromColor(color), hslColor));
            }
        }
        std::vector<Color> expectedColors = {
          Color(0xff000000),
          Color(0xff260d0d),
          Color(0xff4d1a1a),
          Color(0xff732626),
          Color(0xff993333),
          Color(0xffbf4040),
          Color(0xffcc6666),
          Color(0xffd98c8c),
          Color(0xffe6b3b3),
          Color(0xfff2d9d9),
          Color(0xffffffff)
        };
         EXPECT_EQ(output.size(), expectedColors.size());
        for(size_t i = 0; i < output.size(); i++)
        {
            EXPECT_EQ(output[i], expectedColors[i]);
        }
    }

    TEST(HSLColorTest, LerpIdenticalAB) {
        EXPECT_EQ(HSLColor::lerp(nullptr, nullptr, 0), std::nullopt);
        const HSLColor color(1.0, 0.0, 0.5, 0.5);
        EXPECT_EQ(HSLColor::lerp(&color, &color, 0.5), color);
    }

    TEST(HSLColorTest, LerpHueCorrectly) {
        std::vector<Color> output;
        const HSLColor startColor(1.0, 0.0, 0.5, 0.5);
        const HSLColor endColor(1.0, 360.0, 0.5, 0.5);

        for (double t = -0.5; t < 1.5; t += 0.1) {
            output.push_back(HSLColor::lerp(&startColor, &endColor, t).value().toColor());
        }
        std::vector<Color> expectedColors = {
          Color(0xff40bfbf),
          Color(0xff4073bf),
          Color(0xff5940bf),
          Color(0xffa640bf),
          Color(0xffbf408c),
          Color(0xffbf4040),
          Color(0xffbf8c40),
          Color(0xffa6bf40),
          Color(0xff59bf40),
          Color(0xff40bf73),
          Color(0xff40bfbf),
          Color(0xff4073bf),
          Color(0xff5940bf),
          Color(0xffa640bf),
          Color(0xffbf408c),
          Color(0xffbf4040),
          Color(0xffbf8c40),
          Color(0xffa6bf40),
          Color(0xff59bf40),
          Color(0xff40bf73)
        };
         EXPECT_EQ(output.size(), expectedColors.size());
        for(size_t i = 0; i < output.size(); i++)
        {
            EXPECT_EQ(output[i], expectedColors[i]);
        }
    }

    TEST(HSLColorTest, LerpSaturationCorrectly) {
        std::vector<Color> output;
        const HSLColor startColor(1.0, 0.0, 0.0, 0.5);
        const HSLColor endColor(1.0, 0.0, 1.0, 0.5);

        for (double t = -0.1; t < 1.1; t += 0.1) {
            output.push_back(HSLColor::lerp(&startColor, &endColor, t).value().toColor());
        }
        std::vector<Color> expectedColors = {
          Color(0xff808080),
          Color(0xff808080),
          Color(0xff8c7373),
          Color(0xff996666),
          Color(0xffa65959),
          Color(0xffb34d4d),
          Color(0xffbf4040),
          Color(0xffcc3333),
          Color(0xffd92626),
          Color(0xffe51a1a),
          Color(0xfff20d0d),
          Color(0xffff0000),
          Color(0xffff0000)
        };
         EXPECT_EQ(output.size(), expectedColors.size());
        for(size_t i = 0; i < output.size(); i++)
        {
            EXPECT_EQ(output[i], expectedColors[i]);
        }
    }

    TEST(HSLColorTest, LerpLightnessCorrectly) {
        std::vector<Color> output;
        const HSLColor startColor(1.0, 0.0, 0.5, 0.0);
        const HSLColor endColor(1.0, 0.0, 0.5, 1.0);

        for (double t = -0.1; t < 1.1; t += 0.1) {
            output.push_back(HSLColor::lerp(&startColor, &endColor, t).value().toColor());
        }
        std::vector<Color> expectedColors = {
          Color(0xff000000),
          Color(0xff000000),
          Color(0xff260d0d),
          Color(0xff4d1a1a),
          Color(0xff732626),
          Color(0xff993333),
          Color(0xffbf4040),
          Color(0xffcc6666),
          Color(0xffd98c8c),
          Color(0xffe6b3b3),
          Color(0xfff2d9d9),
          Color(0xffffffff),
          Color(0xffffffff)
        };
         EXPECT_EQ(output.size(), expectedColors.size());
        for(size_t i = 0; i < output.size(); i++)
        {
            EXPECT_EQ(output[i], expectedColors[i]);
        }
    }
    TEST(ColorSwatchTest, BasicTests) {
      const int colorValue = 0xFF027223;
      const std::unordered_map<std::string, Color> swatchData = {
          {"2259 C", Color(0xFF027223)},
          {"2273 C", Color(0xFF257226)},
          {"2426 XGC", Color(0xFF00932F)},
          {"7732 XGC", Color(0xFF007940)},
      };

      const ColorSwatch<std::string> greens1(colorValue, swatchData);
      const ColorSwatch<std::string> greens2(colorValue, swatchData);

      EXPECT_EQ(greens1, greens2);
      EXPECT_EQ(greens1["2259 C"]->getValue(), Color(0xFF027223).getValue());
      EXPECT_EQ(greens1.primary.getValue(), static_cast<int32_t>(0xFF027223));
    }

  TEST(ColorSwatchTest, LerpTest)
  {
        const ColorSwatch<int> swatchA(0x00000000, {{1, Color(0x00000000)}});
        const ColorSwatch<int> swatchB(0xFFFFFFFF, {{1, Color(0xFFFFFFFF)}});

        auto a = ColorSwatch<int>::lerp(&swatchA, &swatchB, 0.0).value();
        auto b = ColorSwatch<int>(0x00000000, {{1, Color(0x00000000)}});
        EXPECT_EQ(a, b);
        auto c = ColorSwatch<int>::lerp(&swatchA, &swatchB, 0.5).value();
        // auto d = ColorSwatch<int>(0x7F7F7F7F, {{1, Color(0x7F7F7F7F)}});
        auto d = ColorSwatch<int>(0x80808080, {{1, Color(0x80808080)}});
        EXPECT_EQ(c, d);
        EXPECT_EQ(ColorSwatch<int>::lerp(&swatchA, &swatchB, 1.0).value(),
                ColorSwatch<int>(0xFFFFFFFF, {{1, Color(0xFFFFFFFF)}}) );
        EXPECT_EQ(ColorSwatch<int>::lerp(&swatchA, &swatchB, -0.1).value(),
                ColorSwatch<int>(0x00000000, {{1, Color(0x00000000)}}) );
        EXPECT_EQ(ColorSwatch<int>::lerp(&swatchA, &swatchB, 1.1).value(),
                ColorSwatch<int>(0xFFFFFFFF, {{1, Color(0xFFFFFFFF)}}) );

  }

    TEST(ColorSwatchTest, LerpIdenticalAB) {
        EXPECT_EQ(ColorSwatch<int>::lerp(nullptr, nullptr, 0), std::nullopt);
        const ColorSwatch<int> color(0x00000000, {{1, Color(0x00000000)}});
        EXPECT_EQ(ColorSwatch<int>::lerp(&color, &color, 0.5), color);
    }

} // namespace keels