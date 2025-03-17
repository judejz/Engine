// Copyright 2014 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "linear_border.h"
#include "flutter/fml/memory/ref_ptr.h"

namespace keels {

const Rect kCanvasRect(0.0, 0.0, 100.0, 100.0);
const BorderSide kBorderSide(Color(0x0f00ff00), 4.0 );

// Helper functions to match Dart's rectIncludes
std::vector<Offset> rectIncludes(const Rect& r) {
    return {r.topLeft(), r.topRight(), r.bottomLeft(), r.bottomRight(), r.center()};
}

const std::vector<Offset> kLeftRectIncludes = rectIncludes(Rect(0.0, 0.0, 4.0, 100.0));
const std::vector<Offset> kRightRectIncludes = rectIncludes(Rect(96.0, 0.0, 100.0, 100.0));
const std::vector<Offset> kTopRectIncludes = rectIncludes(Rect(0.0, 0.0, 100.0, 4.0));
const std::vector<Offset> kBottomRectIncludes = rectIncludes(Rect(0.0, 96.0, 100.0, 100.0));

class LinearBorderTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// Test LinearBorderEdge defaults
TEST_F(LinearBorderTest, LinearBorderEdgeDefaults) {
    LinearBorderEdge edge;
    EXPECT_EQ(edge.size(), 1.0);
    EXPECT_EQ(edge.alignment(), 0.0);
}

// Test LinearBorder defaults
TEST_F(LinearBorderTest, LinearBorderDefaults) {
    auto expectEmptyBorder = [](const LinearBorder& border) {
        EXPECT_EQ(border.side_, BorderSide::none);
        EXPECT_EQ(* static_cast<EdgeInsets*>(border.getDimensions().get()), EdgeInsets::all(0.0));
        EXPECT_FALSE(border.preferPaintInterior());
        EXPECT_EQ(border.start(), nullptr);
        EXPECT_EQ(border.end(), nullptr);
        EXPECT_EQ(border.top(), nullptr);
        EXPECT_EQ(border.bottom(), nullptr);
    };

    expectEmptyBorder(LinearBorder::none);

    LinearBorder startBorder = LinearBorder::createStart();
    EXPECT_EQ(startBorder.side_, BorderSide::none);
    EXPECT_NE(startBorder.start(), nullptr);
    EXPECT_EQ(startBorder.start()->size(), 1.0);
    EXPECT_EQ(startBorder.start()->alignment(), 0.0);
    EXPECT_EQ(startBorder.end(), nullptr);
    EXPECT_EQ(startBorder.top(), nullptr);
    EXPECT_EQ(startBorder.bottom(), nullptr);

    LinearBorder endBorder = LinearBorder::createEnd();
    EXPECT_EQ(endBorder.side_, BorderSide::none);
    EXPECT_EQ(endBorder.start(), nullptr);
    EXPECT_NE(endBorder.end(), nullptr);
    EXPECT_EQ(endBorder.top(), nullptr);
    EXPECT_EQ(endBorder.bottom(), nullptr);

    LinearBorder topBorder = LinearBorder::createTop();
    EXPECT_EQ(topBorder.side_, BorderSide::none);
    EXPECT_EQ(topBorder.start(), nullptr);
    EXPECT_EQ(topBorder.end(), nullptr);
    EXPECT_NE(topBorder.top(), nullptr);
    EXPECT_EQ(topBorder.bottom(), nullptr);

    LinearBorder bottomBorder = LinearBorder::createBottom();
    EXPECT_EQ(bottomBorder.side_, BorderSide::none);
    EXPECT_EQ(bottomBorder.start(), nullptr);
    EXPECT_EQ(bottomBorder.end(), nullptr);
    EXPECT_EQ(bottomBorder.top(), nullptr);
    EXPECT_NE(bottomBorder.bottom(), nullptr);
}

// Test copyWith, equality and hashCode
TEST_F(LinearBorderTest, CopyWithEqualityHashCode) {
    EXPECT_EQ(LinearBorder::none, *LinearBorder::none.copyWith(BorderSide::none));
    EXPECT_EQ(LinearBorder::none.getHashCode(),  static_cast<LinearBorder*>(LinearBorder::none.copyWith(BorderSide::none).get())->getHashCode());
    
    const BorderSide side(Color(0xff123456), 10.0);
    auto copied = LinearBorder::none.copyWith(side);
    EXPECT_EQ(*static_cast<LinearBorder*> (copied.get()), LinearBorder(side));
}

// Test lerp with identical borders
TEST_F(LinearBorderTest, LerpIdentical) {
    EXPECT_EQ(OutlinedBorder::lerp(nullptr, nullptr, 0.0), nullptr);
    auto border =  std::make_shared<LinearBorder>();
    auto lerped = OutlinedBorder::lerp(border, border, 0.5);
    EXPECT_EQ(border.get(), lerped.get());  // Check for object identity
}

// Test LinearBorderEdge lerp with identical edges
TEST_F(LinearBorderTest, LinearBorderEdgeLerpIdentical) {
    EXPECT_EQ(LinearBorder::lerp(nullptr, nullptr, 0.0), nullptr);
   auto edge = std::make_shared<LinearBorderEdge>();
    auto lerped = LinearBorder::lerp(edge, edge, 0.5);
    EXPECT_EQ(edge ,  lerped);  // Check for object identity
}

// Test toString()
TEST_F(LinearBorderTest, ToString) {
    EXPECT_EQ(LinearBorderEdge(0.5, -0.5).toString(), 
              "LinearBorderEdge(size: 0.5, alignment: -0.5)");
    EXPECT_EQ(LinearBorder::none.toString(), "LinearBorder.none");
    
    const BorderSide side(Color(0xff123456), 10.0);
    EXPECT_EQ(LinearBorder(side).toString(), 
              "LinearBorder(side: BorderSide(color: Color(0xff123456), width: 10.0))");
              
    LinearBorder complexBorder(
        side,
        std::make_shared<LinearBorderEdge>(0.0, -0.75),
        std::make_shared<LinearBorderEdge>(0.25, -0.5),
        std::make_shared<LinearBorderEdge>(0.5, 0.5),
        std::make_shared<LinearBorderEdge>(0.75, 0.75)
    );
    EXPECT_EQ(complexBorder.toString(),
              "LinearBorder(side: BorderSide(color: Color(0xff123456), width: 10.0), start: LinearBorderEdge(size: 0, alignment: -0.75), end: LinearBorderEdge(size: 0.25, alignment: -0.5), top: LinearBorderEdge(size: 0.5, alignment: 0.5), bottom: LinearBorderEdge(size: 0.75, alignment: 0.75))");
}

// // Test LinearBorder.start()
// TEST_F(LinearBorderTest, StartBorder) {
//     LinearBorder border = LinearBorder::createStart(kBorderSide);
//     flutter::MockCanvas canvas;
    
//     // LTR test
//     EXPECT_CALL(canvas, drawPath(testing::_, 
//         testing::AllOf(
//             testing::Field(&Paint::color_, std::make_shared<Color>(kBorderSide.color_)),
//             testing::Field(&Paint::style_, PaintingStyle::FILL)
//         )
//     )).WillOnce(testing::Invoke([&](const Path* path, const Paint&) {
//         for (const auto& offset : kLeftRectIncludes) {
//             EXPECT_TRUE(path->contains(offset));
//         }
//         for (const auto& offset : kRightRectIncludes) {
//             EXPECT_FALSE(path->contains(offset));
//         }
//     }));
//     border.paint(canvas, kCanvasRect, TextDirection::LTR);

//     // RTL test
//     EXPECT_CALL(canvas, drawPath(testing::_, 
//         testing::AllOf(
//             testing::Field(&Paint::color_, std::make_shared<Color>(kBorderSide.color_)),
//             testing::Field(&Paint::style_, PaintingStyle::FILL)
//         )
//     )).WillOnce(testing::Invoke([&](const Path* path, const Paint&) {
//         for (const auto& offset : kRightRectIncludes) {
//             EXPECT_TRUE(path->contains(offset));
//         }
//         for (const auto& offset : kLeftRectIncludes) {
//             EXPECT_FALSE(path->contains(offset));
//         }
//     }));
//     border.paint(canvas, kCanvasRect, TextDirection::RTL);
// }

// // Test LinearBorder.end()
// TEST_F(LinearBorderTest, EndBorder) {
//     LinearBorder border = LinearBorder::createEnd(kBorderSide);
//     flutter::MockCanvas canvas;
    
//     // LTR test
//     EXPECT_CALL(canvas, drawPath(testing::_, 
//         testing::AllOf(
//             testing::Field(&Paint::color_, std::make_shared<Color>(kBorderSide.color_)),
//             testing::Field(&Paint::style_, PaintingStyle::FILL)
//         )
//     )).WillOnce(testing::Invoke([&](const Path* path, const Paint&) {
//         for (const auto& offset : kRightRectIncludes) {
//             EXPECT_TRUE(path->contains(offset));
//         }
//         for (const auto& offset : kLeftRectIncludes) {
//             EXPECT_FALSE(path->contains(offset));
//         }
//     }));
//     border.paint(canvas, kCanvasRect, TextDirection::LTR);

//     // RTL test
//     EXPECT_CALL(canvas, drawPath(testing::_, 
//         testing::AllOf(
//             testing::Field(&Paint::color_, std::make_shared<Color>(kBorderSide.color_)),
//             testing::Field(&Paint::style_, PaintingStyle::FILL)
//         )
//     )).WillOnce(testing::Invoke([&](const Path* path, const Paint&) {
//         for (const auto& offset : kLeftRectIncludes) {
//             EXPECT_TRUE(path->contains(offset));
//         }
//         for (const auto& offset : kRightRectIncludes) {
//             EXPECT_FALSE(path->contains(offset));
//         }
//     }));
//     border.paint(canvas, kCanvasRect, TextDirection::RTL);
// }

// // Test LinearBorder.top()
// TEST_F(LinearBorderTest, TopBorder) {
//     LinearBorder border = LinearBorder::createTop(kBorderSide);
//     flutter::MockCanvas canvas;
    
//     EXPECT_CALL(canvas, drawPath(testing::_, 
//         testing::AllOf(
//             testing::Field(&Paint::color_, std::make_shared<Color>(kBorderSide.color_)),
//             testing::Field(&Paint::style_, PaintingStyle::FILL)
//         )
//     )).WillOnce(testing::Invoke([&](const Path* path, const Paint&) {
//         for (const auto& offset : kTopRectIncludes) {
//             EXPECT_TRUE(path->contains(offset));
//         }
//         for (const auto& offset : kBottomRectIncludes) {
//             EXPECT_FALSE(path->contains(offset));
//         }
//     }));
//     border.paint(canvas, kCanvasRect, TextDirection::LTR);
// }

// // Test LinearBorder.bottom()
// TEST_F(LinearBorderTest, BottomBorder) {
//     LinearBorder border = LinearBorder::createBottom(kBorderSide);
//     flutter::MockCanvas canvas;
    
//     EXPECT_CALL(canvas, drawPath(testing::_, 
//         testing::AllOf(
//             testing::Field(&Paint::color_, std::make_shared<Color>(kBorderSide.color_)),
//             testing::Field(&Paint::style_, PaintingStyle::FILL)
//         )
//     )).WillOnce(testing::Invoke([&](const Path* path, const Paint&) {
//         for (const auto& offset : kBottomRectIncludes) {
//             EXPECT_TRUE(path->contains(offset));
//         }
//         for (const auto& offset : kTopRectIncludes) {
//             EXPECT_FALSE(path->contains(offset));
//         }
//     }));
//     border.paint(canvas, kCanvasRect, TextDirection::LTR);
// }
}  // namespace keels