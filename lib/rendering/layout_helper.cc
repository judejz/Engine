#include "layout_helper.h"

namespace keels {
Size ChildLayoutHelper::dryLayoutChild(std::shared_ptr<RenderBox> child, const BoxConstraints& constraints) {
    return child->getDryLayout(constraints);
}

Size ChildLayoutHelper::layoutChild(std::shared_ptr<RenderBox> child, std::shared_ptr<BoxConstraints> constraints) {
    child->layout(constraints, true); // parentUsesSize = true
    return child->getSize();
}
} // namespace keels