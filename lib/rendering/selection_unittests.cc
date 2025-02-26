#include <gtest/gtest.h>
#include <sstream>
#include <optional>
#include "selection.h"

namespace keels {

const Rect rect = Rect::fromLTWH(100, 100, 200, 500);
    
const Offset outsideTopLeft{50, 50};
const Offset outsideLeft{50, 200};
const Offset outsideBottomLeft{50, 700};
const Offset outsideTop{200, 50};
const Offset outsideTopRight{350, 50};
const Offset outsideRight{350, 200};
const Offset outsideBottomRight{350, 700};
const Offset outsideBottom{200, 700};
const Offset center{150, 300};


TEST(SelectionUtilsTest, SelectionBasedOnRectWorks) {
    EXPECT_EQ(SelectionUtils::getResultBasedOnRect(rect, outsideTopLeft), SelectionResult::PREVIOUS);
    EXPECT_EQ(SelectionUtils::getResultBasedOnRect(rect, outsideLeft), SelectionResult::PREVIOUS);
    EXPECT_EQ(SelectionUtils::getResultBasedOnRect(rect, outsideBottomLeft), SelectionResult::NEXT);
    EXPECT_EQ(SelectionUtils::getResultBasedOnRect(rect, outsideTop), SelectionResult::PREVIOUS);
    EXPECT_EQ(SelectionUtils::getResultBasedOnRect(rect, outsideTopRight), SelectionResult::PREVIOUS);
    EXPECT_EQ(SelectionUtils::getResultBasedOnRect(rect, outsideRight), SelectionResult::NEXT);
    EXPECT_EQ(SelectionUtils::getResultBasedOnRect(rect, outsideBottomRight), SelectionResult::NEXT);
    EXPECT_EQ(SelectionUtils::getResultBasedOnRect(rect, outsideBottom), SelectionResult::NEXT);
    EXPECT_EQ(SelectionUtils::getResultBasedOnRect(rect, center), SelectionResult::END);
}

TEST(SelectionUtilsTest, AdjustDragOffsetLtr) {
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideTopLeft), rect.topLeft());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideLeft), rect.topLeft());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideBottomLeft), rect.bottomRight());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideTop), rect.topLeft());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideTopRight), rect.topLeft());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideRight), rect.bottomRight());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideBottomRight), rect.bottomRight());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideBottom), rect.bottomRight());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, center), center);
}

TEST(SelectionUtilsTest, AdjustDragOffsetRtl) {
    const TextDirection dir = TextDirection::RTL;
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideTopLeft, dir), rect.topRight());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideLeft, dir), rect.topRight());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideBottomLeft, dir), rect.bottomLeft());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideTop, dir), rect.topRight());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideTopRight, dir), rect.topRight());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideRight, dir), rect.bottomLeft());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideBottomRight, dir), rect.bottomLeft());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, outsideBottom, dir), rect.bottomLeft());
    EXPECT_EQ(SelectionUtils::adjustDragOffset(rect, center, dir), center);
}


} // namespace keels