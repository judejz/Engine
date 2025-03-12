// Copyright 2014 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <gtest/gtest.h>
#include "beveled_rectangle_border.h"
#include "flutter/fml/memory/ref_ptr.h"

namespace keels {

class BeveledRectangleBorderTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// Test default constructor values
TEST_F(BeveledRectangleBorderTest, Defaults) {
    const BeveledRectangleBorder border;
    EXPECT_EQ(border.side_, BorderSide::none);
    EXPECT_EQ(border.borderRadius(), BorderRadius::zero);
}

// Test copyWith, equality and hashCode
TEST_F(BeveledRectangleBorderTest, CopyWithEqualityHashCode) {
    BeveledRectangleBorder defaultBorder;
    auto copiedDefault = static_cast<BeveledRectangleBorder*>(defaultBorder.copyWith(BorderSide::none).get());
    EXPECT_EQ(defaultBorder, *copiedDefault);
    EXPECT_EQ(defaultBorder.getHashCode(), copiedDefault->getHashCode());

    const BorderSide side(Color(0xff123456), 10.0);
    const BorderRadius radius = BorderRadius(Radius(16.0));
    
    auto border1 = BeveledRectangleBorder();
    auto border2 = border1.copyWith(side);
    auto border3 = BeveledRectangleBorder(side, radius);
    auto border4 = static_cast<BeveledRectangleBorder*>(border1.copyWith(side, radius).get());
    
    EXPECT_EQ(border3, *border4);
}

// Test scale and lerp operations
TEST_F(BeveledRectangleBorderTest, ScaleAndLerp) {
    auto c10 = std::make_shared<BeveledRectangleBorder>(
        BorderSide(Color(0xFF000000), 10.0),
        BorderRadius(Radius(100.0))
    );
    auto  c15 = std::make_shared<BeveledRectangleBorder>(
        BorderSide(Color(0xFF000000), 15.0),
        BorderRadius(Radius(150.0))
    );
    auto c20 = std::make_shared<BeveledRectangleBorder>(
        BorderSide(Color(0xFF000000), 20.0),
        BorderRadius(Radius(200.0))
    );
    EXPECT_EQ(*static_cast<EdgeInsets*>(c10->getDimensions().get()), EdgeInsets::all(10.0));
    EXPECT_EQ(*static_cast<BeveledRectangleBorder*>(c10->scale(2.0).get()), *c20);
    EXPECT_EQ(*static_cast<BeveledRectangleBorder*>(c20->scale(0.5).get()), *c10);
    
    EXPECT_EQ(*static_cast<BeveledRectangleBorder*>(ShapeBorder::lerp(c10, c20, 0.0).get()), *c10);
    EXPECT_EQ(*static_cast<BeveledRectangleBorder*>(ShapeBorder::lerp(c10, c20, 0.5).get()), *c15);
    EXPECT_EQ(*static_cast<BeveledRectangleBorder*>(ShapeBorder::lerp(c10, c20, 1.0).get()), *c20);
}

// the following ut depends on ui::CanvasPath::Create, but now it will be crashed, please fix it
// // Test with zero border radius
// TEST_F(BeveledRectangleBorderTest, ZeroBorderRadius) {
//     const Rect rect1(10.0, 20.0, 30.0, 40.0);
    
//     BeveledRectangleBorder border;
//     auto outerPath = border.getOuterPath(rect1);
//     auto innerPath = border.getInnerPath(rect1);
    
//     // Check if points are included/excluded
//     EXPECT_TRUE(outerPath->contains(Offset(10.0, 20.0)));
//     EXPECT_TRUE(outerPath->contains(Offset(20.0, 30.0)));
//     EXPECT_FALSE(outerPath->contains(Offset(9.0, 19.0)));
//     EXPECT_FALSE(outerPath->contains(Offset(31.0, 41.0)));
    
//     EXPECT_TRUE(innerPath->contains(Offset(10.0, 20.0)));
//     EXPECT_TRUE(innerPath->contains(Offset(20.0, 30.0)));
//     EXPECT_FALSE(innerPath->contains(Offset(9.0, 19.0)));
//     EXPECT_FALSE(innerPath->contains(Offset(31.0, 41.0)));

//     const BorderSide side(4.0);
//     BeveledRectangleBorder borderWithSide(side);
//     auto innerPathWithSide = borderWithSide.getInnerPath(rect1);
    
//     EXPECT_TRUE(innerPathWithSide->contains(Offset(14.0, 24.0)));
//     EXPECT_TRUE(innerPathWithSide->contains(Offset(16.0, 26.0)));
//     EXPECT_FALSE(innerPathWithSide->contains(Offset(9.0, 23.0)));
//     EXPECT_FALSE(innerPathWithSide->contains(Offset(27.0, 37.0)));
// }

// // // Test with non-zero border radius
// TEST_F(BeveledRectangleBorderTest, NonZeroBorderRadius) {
//     const Rect rect(10.0, 20.0, 30.0, 40.0);
//     const BeveledRectangleBorder border(
//         BorderSide::none,
//         BorderRadius(Radius(5.0))
//     );
    
//     auto outerPath = border.getOuterPath(rect);
//     auto innerPath = border.getInnerPath(rect);
    
//     EXPECT_TRUE(outerPath->contains(Offset(15.0, 25.0)));
//     EXPECT_TRUE(outerPath->contains(Offset(20.0, 30.0)));
//     EXPECT_FALSE(outerPath->contains(Offset(10.0, 20.0)));
//     EXPECT_FALSE(outerPath->contains(Offset(30.0, 40.0)));
    
//     EXPECT_TRUE(innerPath->contains(Offset(15.0, 25.0)));
//     EXPECT_TRUE(innerPath->contains(Offset(20.0, 30.0)));
//     EXPECT_FALSE(innerPath->contains(Offset(10.0, 20.0)));
//     EXPECT_FALSE(innerPath->contains(Offset(30.0, 40.0)));
// }

// // Test with directional border radius
// TEST_F(BeveledRectangleBorderTest, DirectionalBorderRadius) {
//     const Rect rect(10.0, 20.0, 30.0, 40.0);
//     const BorderRadius directionalRadius = BorderRadius(
//         Radius(5.0),  // topStart
//         Radius(0.0),  // topEnd
//         Radius(5.0),  // bottomStart
//         Radius(0.0)   // bottomEnd
//     );
    
//     const BeveledRectangleBorder border(BorderSide::none, directionalRadius);
    
//     auto outerPathLtr = border.getOuterPath(rect, TextDirection::LTR);
//     auto innerPathLtr = border.getInnerPath(rect, TextDirection::LTR);
    
//     EXPECT_TRUE(outerPathLtr->contains(Offset(15.0, 25.0)));
//     EXPECT_TRUE(outerPathLtr->contains(Offset(20.0, 30.0)));
//     EXPECT_FALSE(outerPathLtr->contains(Offset(10.0, 20.0)));
//     EXPECT_FALSE(outerPathLtr->contains(Offset(10.0, 40.0)));
    
//     auto outerPathRtl = border.getOuterPath(rect, TextDirection::RTL);
//     auto innerPathRtl = border.getInnerPath(rect, TextDirection::RTL);
    
//     EXPECT_TRUE(outerPathRtl->contains(Offset(25.0, 35.0)));
//     EXPECT_TRUE(outerPathRtl->contains(Offset(25.0, 25.0)));
//     EXPECT_FALSE(outerPathRtl->contains(Offset(30.0, 20.0)));
//     EXPECT_FALSE(outerPathRtl->contains(Offset(30.0, 40.0)));
// }

// // // Test with stroke alignment
// TEST_F(BeveledRectangleBorderTest, StrokeAlign) {
//     const BorderRadius borderRadius = BorderRadius(Radius(10.0));
    
//     const BeveledRectangleBorder inside(
//         BorderSide(Color(0xFF000000), 10.0),
//         borderRadius
//     );
//     const BeveledRectangleBorder center(
//         BorderSide(Color(0x00000000), 10.0, BorderStyle::solid, BorderSide::strokeAlignCenter),
//         borderRadius
//     );
//     const BeveledRectangleBorder outside(
//         BorderSide(Color(0x00000000), 10.0, BorderStyle::solid, BorderSide::strokeAlignOutside),
//         borderRadius
//     );
    
//     EXPECT_EQ(*static_cast<EdgeInsets*>(inside.getDimensions().get()), EdgeInsets::all(10.0));
//     EXPECT_EQ(*static_cast<EdgeInsets*>(center.getDimensions().get()), EdgeInsets::all(5.0));
//     EXPECT_EQ(*static_cast<EdgeInsets*>(outside.getDimensions().get()), EdgeInsets::all(0.0));
    
//     const Rect rect(0.0, 0.0, 120.0, 40.0);
    
//     auto insidePath = inside.getInnerPath(rect);
//     EXPECT_TRUE(insidePath->contains(Offset(10.0, 20.0)));
//     EXPECT_TRUE(insidePath->contains(Offset(100.0, 10.0)));
//     EXPECT_FALSE(insidePath->contains(Offset(9.0, 9.0)));
//     EXPECT_FALSE(insidePath->contains(Offset(110.0, 31.0)));
    
//     auto centerPath = center.getInnerPath(rect);
//     EXPECT_TRUE(centerPath->contains(Offset(9.0, 9.0)));
//     EXPECT_TRUE(centerPath->contains(Offset(100.0, 10.0)));
//     EXPECT_FALSE(centerPath->contains(Offset(4.0, 4.0)));
//     EXPECT_FALSE(centerPath->contains(Offset(116.0, 31.0)));
    
//     auto outsidePath = outside.getInnerPath(rect);
//     EXPECT_TRUE(outsidePath->contains(Offset(5.0, 5.0)));
//     EXPECT_TRUE(outsidePath->contains(Offset(110.0, 0.0)));
//     EXPECT_FALSE(outsidePath->contains(Offset(0.0, 0.0)));
//     EXPECT_FALSE(outsidePath->contains(Offset(120.0, 0.0)));
// }
}  // namespace keels