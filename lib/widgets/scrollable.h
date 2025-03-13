#ifndef FLUTTER_LIB_WIDGETS_SCROLLABLE_H
#define FLUTTER_LIB_WIDGETS_SCROLLABLE_H

#include <cstdint>
#include <memory>
#include <vector>
#include "flutter/lib/rendering/proxy_box.h"
#include "flutter/lib/widgets/scroll_position.h"
#include "flutter/lib/semantics/semantics.h"

namespace keels {
class _RenderScrollSemantics : public RenderProxyBox {
public:
    _RenderScrollSemantics(
        const std::shared_ptr<ScrollPosition>& position,
        bool allowImplicitScrolling,
        int64_t semanticChildCount = -1,
        const std::shared_ptr<RenderBox>& child = nullptr
    );

    /// Whether this render object is excluded from the semantic tree.
    const std::shared_ptr<ScrollPosition>& getPosition() const;
    void setPosition(const std::shared_ptr<ScrollPosition>& value);

    /// Whether this node can be scrolled implicitly.
    bool getAllowImplicitScrolling() const;
    void setAllowImplicitScrolling(const bool value);

    int64_t getSemanticChildCount() const;
    void setSemanticChildCount(const int64_t value);

    void describeSemanticsConfiguration(SemanticsConfiguration& config) override;
    void assembleSemanticsNode(
        SemanticsNode& node,
        SemanticsConfiguration config,
        std::vector<std::shared_ptr<SemanticsNode>> children
    ) override;
    void clearSemantics() override;

private:
    std::shared_ptr<ScrollPosition> _position;
    bool _allowImplicitScrolling;
    int64_t _semanticChildCount = -1;
    std::shared_ptr<SemanticsNode> _innerNode;
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLLABLE_H