#include <cassert>
#include "flutter/lib/rendering/viewport.h"
#include "flutter/lib/widgets/scrollable.h"
namespace keels {
_RenderScrollSemantics::_RenderScrollSemantics(
    const std::shared_ptr<ScrollPosition>& position,
    bool allowImplicitScrolling,
    int64_t semanticChildCount,
    const std::shared_ptr<RenderBox>& child
) : RenderProxyBox(child),
    _position(position),
    _allowImplicitScrolling(allowImplicitScrolling),
    _semanticChildCount(semanticChildCount) {
        auto listener = std::make_shared<VoidCallback>([this](){
            markNeedsSemanticsUpdate();
        });
        position->addListener(listener);
}

const std::shared_ptr<ScrollPosition>& _RenderScrollSemantics::getPosition() const {
    return _position;
}

void _RenderScrollSemantics::setPosition(const std::shared_ptr<ScrollPosition>& value) {
    if (value == _position) {
        return;
    }
    auto listener = std::make_shared<VoidCallback>([this](){
        markNeedsSemanticsUpdate();
    });
    _position->removeListener(listener);
    _position = value;
    _position->addListener(listener);
    markNeedsSemanticsUpdate();
}

bool _RenderScrollSemantics::getAllowImplicitScrolling() const {
    return _allowImplicitScrolling;
}

void _RenderScrollSemantics::setAllowImplicitScrolling(const bool value) {
    if (value == _allowImplicitScrolling) {
        return;
    }
    _allowImplicitScrolling = value;
    markNeedsSemanticsUpdate();
}

int64_t _RenderScrollSemantics::getSemanticChildCount() const {
    return _semanticChildCount;
}

void _RenderScrollSemantics::setSemanticChildCount(const int64_t value) {
    if (value == _semanticChildCount) {
        return;
    }
    _semanticChildCount = value;
    markNeedsSemanticsUpdate();
}

void _RenderScrollSemantics::describeSemanticsConfiguration(SemanticsConfiguration& config) {
    RenderProxyBox::describeSemanticsConfiguration(config);
    config.setIsSemanticBoundary(true);
    if (_position->haveDimensions()) {
        config.setHasImplicitScrolling(_allowImplicitScrolling);
        config.setScrollPosition(_position->getPixels());
        config.setScrollExtentMax(_position->getMaxScrollExtent());
        config.setScrollExtentMin(_position->getMinScrollExtent());
        config.setScrollChildCount(_semanticChildCount);
    }
}

void _RenderScrollSemantics::assembleSemanticsNode(
    SemanticsNode& node, SemanticsConfiguration config, std::vector<std::shared_ptr<SemanticsNode>> children)
{
    if (children.empty() || !children.front()->isTagged(RenderViewport::useTwoPaneSemantics)) {
        _innerNode = nullptr;
        RenderProxyBox::assembleSemanticsNode(node, config, children);
        return;
    }

    if (_innerNode == nullptr) {
        // [TODO] : SemanticsNode(key, showOnScreen) showOnScreen: VoidCallback
        // dart: (_innerNode ??= SemanticsNode(showOnScreen: showOnScreen)).rect = node.rect;
        _innerNode = std::make_shared<SemanticsNode>();
    }
    _innerNode->setRect(node.getRect());

    int64_t firstVisibleIndex = -1;
    std::vector<std::shared_ptr<SemanticsNode>> excluded = { _innerNode };
    std::vector<std::shared_ptr<SemanticsNode>> included;

    for (const auto& child : children) {
        assert(child->isTagged(RenderViewport::useTwoPaneSemantics));
        if (child->isTagged(RenderViewport::excludeFromScrolling)) {
            excluded.push_back(child);
        } else {
            if (!child->hasFlag(SemanticsFlag::isHidden)) {
                if (firstVisibleIndex == -1) {
                    firstVisibleIndex = child->indexInParent;
                }
            }
            included.push_back(child);
        }
    }
    config.setScrollIndex(firstVisibleIndex);
    node.updateWith(nullptr, excluded);
    _innerNode->updateWith(std::make_shared<SemanticsConfiguration>(config), included);
}

void _RenderScrollSemantics::clearSemantics() {
    RenderProxyBox::clearSemantics();
    _innerNode = nullptr;
}
} // namespace keels