#include "layout_helper.h"

namespace keels {
Size ChildLayoutHelper::dryLayoutChild(std::shared_ptr<RenderBox> child, const BoxConstraints& constraints) {
    return child->getDryLayout(constraints);
}

Size ChildLayoutHelper::layoutChild(std::shared_ptr<RenderBox> child, const BoxConstraints& constraints) {
    std::shared_ptr<const Constraints> constraintsPtr = std::make_shared<BoxConstraints>(constraints);
    child->layout(constraintsPtr, true); // parentUsesSize = true
    return child->getSize();
}
} // namespace keels