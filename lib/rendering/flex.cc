#include "flex.h"

namespace keels {

// If the relevant value of textDirection or verticalDirection is null, this returns null too.
std::optional<bool> startIsTopLeft(Axis direction, std::optional<TextDirection> textDirection, std::optional<VerticalDirection> verticalDirection) {
    switch (direction) {
        case Axis::HORIZONTAL:
            if (!textDirection.has_value()) {
                return std::nullopt;
            }
            switch (*textDirection) {
                case TextDirection::LTR:
                    return true;
                case TextDirection::RTL:
                    return false;
                // [TODO] should not have enumeration value 'UNSET'
                case TextDirection::UNSET:
                    return false;
            }
            break;
        case Axis::VERTICAL:
            if (!verticalDirection.has_value()) {
                return std::nullopt;
            }
            switch (*verticalDirection) {
                case VerticalDirection::DOWN:
                    return true;
                case VerticalDirection::UP:
                    return false;
            }
            break;
    }
    return std::nullopt; // Default case, should not be reached
}

RenderFlex::RenderFlex(
    const std::vector<std::shared_ptr<RenderBox>>& children,
    Axis direction,
    MainAxisSize mainAxisSize,
    MainAxisAlignment mainAxisAlignment,
    CrossAxisAlignment crossAxisAlignment,
    std::optional<TextDirection> textDirection,
    VerticalDirection verticalDirection,
    std::optional<TextBaseline> textBaseline,
    Clip clipBehavior
) : _direction(direction),
    _mainAxisSize(mainAxisSize),
    _mainAxisAlignment(mainAxisAlignment),
    _crossAxisAlignment(crossAxisAlignment),
    _textDirection(textDirection),
    _verticalDirection(verticalDirection),
    _textBaseline(textBaseline),
    _clipBehavior(clipBehavior) {
    for (const auto& child : children) {
        addAll(children);
    }
}

/// The direction to use as the main axis.
void RenderFlex::setDirection(Axis value) {
    if (_direction != value) {
        _direction = value;
        markNeedsLayout();
    }
}

// Setter for mainAxisAlignment
void RenderFlex::setMainAxisAlignment(MainAxisAlignment value) {
    if (_mainAxisAlignment != value) {
        _mainAxisAlignment = value;
        markNeedsLayout();
    }
}

// Setter for mainAxisSize
void RenderFlex::setMainAxisSize(MainAxisSize value) {
    if (_mainAxisSize != value) {
        _mainAxisSize = value;
        markNeedsLayout();
    }
}

// Setter for crossAxisAlignment
void RenderFlex::setCrossAxisAlignment(CrossAxisAlignment value) {
    if (_crossAxisAlignment != value) {
        _crossAxisAlignment = value;
        markNeedsLayout();
    }
}

// Setter for textDirection
void RenderFlex::setTextDirection(std::optional<TextDirection> value) {
    if (_textDirection != value) {
        _textDirection = value;
        markNeedsLayout();
    }
}

// Setter for verticalDirection
void RenderFlex::setVerticalDirection(VerticalDirection value) {
    if (_verticalDirection != value) {
        _verticalDirection = value;
        markNeedsLayout();
    }
}

// Setter for textBaseline
void RenderFlex::setTextBaseline(std::optional<TextBaseline> value) {
    assert(_crossAxisAlignment != CrossAxisAlignment::BASELINE || value.has_value());
    if (_textBaseline != value) {
        _textBaseline = value;
        markNeedsLayout();
    }
}

// Checks whether the necessary directions are set for layout
bool RenderFlex::debugHasNecessaryDirections() const {
    if (getFirstChild() != nullptr && getLastChild() != getFirstChild()) {
        // i.e. there's more than one child
        switch (_direction) {
            case Axis::HORIZONTAL:
                assert(_textDirection.has_value() && "Horizontal RenderFlex with multiple children has a null textDirection, so the layout order is undefined.");
                break;
            case Axis::VERTICAL:
                break;
        }
    }
    if (_mainAxisAlignment == MainAxisAlignment::START ||
        _mainAxisAlignment == MainAxisAlignment::END) {
        switch (_direction) {
            case Axis::HORIZONTAL:
                assert(_textDirection.has_value() && "Horizontal RenderFlex with MainAxisAlignment.start or MainAxisAlignment.end has a null textDirection, so the alignment cannot be resolved.");
                break;
            case Axis::VERTICAL:
                break;
        }
    }
    if (_crossAxisAlignment == CrossAxisAlignment::START ||
        _crossAxisAlignment == CrossAxisAlignment::END) {
        switch (_direction) {
            case Axis::HORIZONTAL:
                break;
            case Axis::VERTICAL:
                assert(_textDirection.has_value() && "Vertical RenderFlex with CrossAxisAlignment.start or CrossAxisAlignment.end has a null textDirection, so the alignment cannot be resolved.");
                break;
        }
    }
    return true;
}

// Setter for clipBehavior
void RenderFlex::setClipBehavior(Clip value) {
    if (value != _clipBehavior) {
        _clipBehavior = value;
        markNeedsPaint();
        markNeedsSemanticsUpdate();
    }
}

// Sets up the parent data for the given child
void RenderFlex::setupParentData(RenderBox* child) {
    FlexParentData* childParentData = static_cast<FlexParentData*>(child->parentData.get());
    if (!childParentData) {
        child->parentData = std::make_shared<FlexParentData>();
    }
}

bool RenderFlex::_canComputeIntrinsics() const {
    return _crossAxisAlignment != CrossAxisAlignment::BASELINE;
}

double RenderFlex::_getIntrinsicSize(Axis sizingDirection, double extent, double (*childSize)(std::shared_ptr<RenderBox>, double)) {
    if (!_canComputeIntrinsics()) {
        // Intrinsics cannot be calculated without a full layout for
        // baseline alignment. Throw an assertion and return 0.0 as documented
        // on [RenderBox.computeMinIntrinsicWidth].
        // [TODO] uncomment assert
        // assert(
        //     false, // Replace with actual debug check if available
        //     "Intrinsics are not available for CrossAxisAlignment.baseline."
        // );
        return 0.0;
    }

    if (_direction == sizingDirection) {
        // INTRINSIC MAIN SIZE
        // Intrinsic main size is the smallest size the flex container can take
        // while maintaining the min/max-content contributions of its flex items.
        double totalFlex = 0.0;
        double inflexibleSpace = 0.0;
        double maxFlexFractionSoFar = 0.0;
        std::shared_ptr<RenderBox> child = getFirstChild();
        while (child != nullptr) {
            int flex = _getFlex(child);
            totalFlex += flex;
            if (flex > 0) {
                double flexFraction = childSize(child, extent) / flex;
                maxFlexFractionSoFar = std::max(maxFlexFractionSoFar, flexFraction);
            } else {
                inflexibleSpace += childSize(child, extent);
            }
            FlexParentData* childParentData = static_cast<FlexParentData*>(child->parentData.get());
            child = childParentData->nextSibling;
        }
        return maxFlexFractionSoFar * totalFlex + inflexibleSpace;
    } else {
        // INTRINSIC CROSS SIZE
        // Intrinsic cross size is the max of the intrinsic cross sizes of the
        // children, after the flexible children are fit into the available space,
        // with the children sized using their max intrinsic dimensions.

        // Get inflexible space using the max intrinsic dimensions of fixed children in the main direction.
        double availableMainSpace = extent;
        int totalFlex = 0;
        double inflexibleSpace = 0.0;
        double maxCrossSize = 0.0;
        std::shared_ptr<RenderBox> child = getFirstChild();
        while (child != nullptr) {
            int flex = _getFlex(child);
            totalFlex += flex;
            if (flex == 0) {
                double mainSize, crossSize;
                if (_direction == Axis::HORIZONTAL) {
                    mainSize = child->getMaxIntrinsicWidth(std::numeric_limits<double>::infinity());
                    crossSize = childSize(child, mainSize);
                } else {
                    mainSize = child->getMaxIntrinsicHeight(std::numeric_limits<double>::infinity());
                    crossSize = childSize(child, mainSize);
                }
                inflexibleSpace += mainSize;
                maxCrossSize = std::max(maxCrossSize, crossSize);
            }
            FlexParentData* childParentData = static_cast<FlexParentData*>(child->parentData.get());
            child = childParentData->nextSibling;
        }

        // Determine the spacePerFlex by allocating the remaining available space.
        // When you're overconstrained spacePerFlex can be negative.
        double spacePerFlex = std::max(0.0, (availableMainSpace - inflexibleSpace) / totalFlex);

        // Size remaining (flexible) items, find the maximum cross size.
        child = getFirstChild();
        while (child != nullptr) {
            int flex = _getFlex(child);
            if (flex > 0) {
                maxCrossSize = std::max(maxCrossSize, childSize(child, spacePerFlex * flex));
            }
            FlexParentData* childParentData = static_cast<FlexParentData*>(child->parentData.get());
            child = childParentData->nextSibling;
        }

        return maxCrossSize;
    }
}

double RenderFlex::computeMinIntrinsicWidth(double height) {
    return _getIntrinsicSize(Axis::HORIZONTAL, height, [](std::shared_ptr<RenderBox> child, double extent) {
        return child->computeMinIntrinsicWidth(extent);
    });
}

double RenderFlex::computeMaxIntrinsicWidth(double height) {
    return _getIntrinsicSize(Axis::HORIZONTAL, height, [](std::shared_ptr<RenderBox> child, double extent) {
        return child->computeMaxIntrinsicWidth(extent);
    });
}

double RenderFlex::computeMinIntrinsicHeight(double width) {
    return _getIntrinsicSize(Axis::VERTICAL, width, [](std::shared_ptr<RenderBox> child, double extent) {
        return child->computeMinIntrinsicHeight(extent);
    });
}

double RenderFlex::computeMaxIntrinsicHeight(double width) {
    return _getIntrinsicSize(Axis::VERTICAL, width, [](std::shared_ptr<RenderBox> child, double extent) {
        return child->computeMaxIntrinsicHeight(extent);
    });
}

std::optional<double> RenderFlex::computeDistanceToActualBaseline(TextBaseline baseline) {
    if (_direction == Axis::HORIZONTAL) {
        return defaultComputeDistanceToHighestActualBaseline(baseline);
    }
    return defaultComputeDistanceToFirstActualBaseline(baseline);
}

int RenderFlex::_getFlex(std::shared_ptr<RenderBox> child) const {
    FlexParentData* childParentData = static_cast<FlexParentData*>(child->parentData.get());
    return childParentData->flex.value_or(0);
}

FlexFit RenderFlex::_getFit(std::shared_ptr<RenderBox> child) const {
    FlexParentData* childParentData = static_cast<FlexParentData*>(child->parentData.get());
    return childParentData->fit.value_or(FlexFit{});
}

double RenderFlex::_getCrossSize(Size size) const {
    double width = size.width();
    double height = size.height();
    return _direction == Axis::HORIZONTAL ? height : width;
}

double RenderFlex::_getMainSize(Size size) const {
    double width = size.width();
    double height = size.height();
    return _direction == Axis::HORIZONTAL ? width : height;
}

Size RenderFlex::_computeDryLayout(const BoxConstraints& constraints) {
    if (!_canComputeIntrinsics()) {
        // [TODO] uncomment below
        // assert(debugCannotComputeDryLayout(
        //     "Dry layout cannot be computed for CrossAxisAlignment.baseline, which requires a full layout."
        // ));
        return Size::zero;
    }

    // [TODO] uncomment below
    // FlutterError* constraintsError = nullptr;
    // assert([&]() {
    //     constraintsError = _debugCheckConstraints(constraints, false);
    //     return true;
    // }());

    // if (constraintsError != nullptr) {
    //     assert(debugCannotComputeDryLayout(constraintsError));
    //     return Size::zero();
    // }

    _LayoutSizes sizes = _computeSizes(
        constraints,
        [](std::shared_ptr<RenderBox> child, const BoxConstraints& innerConstraints) {
            return child->getDryLayout(innerConstraints);
        }
    );

    return constraints.constrain(_direction == Axis::HORIZONTAL
        ? Size(sizes.mainSize, sizes.crossSize)
        : Size(sizes.crossSize, sizes.mainSize));
}

// [TODO] uncomment below
// FlutterError* RenderFlex::_debugCheckConstraints(const BoxConstraints& constraints, bool reportParentConstraints) {
//     FlutterError* result = nullptr;
//     assert([&]() {
//         double maxMainSize = _direction == Axis::HORIZONTAL ? constraints.maxWidth() : constraints.maxHeight();
//         bool canFlex = maxMainSize < std::numeric_limits<double>::infinity();
//         std::shared_ptr<RenderBox> child = firstChild();
//         while (child != nullptr) {
//             int flex = _getFlex(child);
//             if (flex > 0) {
//                 std::string identity = _direction == Axis::HORIZONTAL ? "row" : "column";
//                 std::string axis = _direction == Axis::HORIZONTAL ? "horizontal" : "vertical";
//                 std::string dimension = _direction == Axis::HORIZONTAL ? "width" : "height";
//                 DiagnosticsNode* error = nullptr;
//                 DiagnosticsNode* message = nullptr;
//                 std::vector<DiagnosticsNode*> addendum;
//                 if (!canFlex && (mainAxisSize == MainAxisSize::Max || _getFit(child) == FlexFit::Tight)) {
//                     error = new ErrorSummary("RenderFlex children have non-zero flex but incoming " + dimension + " constraints are unbounded.");
//                     message = new ErrorDescription(
//                         "When a " + identity + " is in a parent that does not provide a finite " + dimension + " constraint, for example "
//                         "if it is in a " + axis + " scrollable, it will try to shrink-wrap its children along the " + axis + " "
//                         "axis. Setting a flex on a child (e.g. using Expanded) indicates that the child is to "
//                         "expand to fill the remaining space in the " + axis + " direction."
//                     );
//                     if (reportParentConstraints) {
//                         std::shared_ptr<RenderBox> node = shared_from_this();
//                         switch (_direction) {
//                             case Axis::HORIZONTAL:
//                                 while (!node->constraints().hasBoundedWidth() && node->parent() != nullptr) {
//                                     node = std::dynamic_pointer_cast<RenderBox>(node->parent());
//                                 }
//                                 if (!node->constraints().hasBoundedWidth()) {
//                                     node = nullptr;
//                                 }
//                                 break;
//                             case Axis::Vertical:
//                                 while (!node->constraints().hasBoundedHeight() && node->parent() != nullptr) {
//                                     node = std::dynamic_pointer_cast<RenderBox>(node->parent());
//                                 }
//                                 if (!node->constraints().hasBoundedHeight()) {
//                                     node = nullptr;
//                                 }
//                                 break;
//                         }
//                         if (node != nullptr) {
//                             addendum.push_back(node->describeForError("The nearest ancestor providing an unbounded width constraint is"));
//                         }
//                     }
//                     addendum.push_back(new ErrorHint("See also: https://flutter.dev/unbounded-constraints"));
//                 } else {
//                     return true;
//                 }
//                 result = FlutterError::fromParts({
//                     error,
//                     message,
//                     new ErrorDescription(
//                         "These two directives are mutually exclusive. If a parent is to shrink-wrap its child, the child "
//                         "cannot simultaneously expand to fit its parent."
//                     ),
//                     new ErrorHint(
//                         "Consider setting mainAxisSize to MainAxisSize.min and using FlexFit.loose fits for the flexible "
//                         "children (using Flexible rather than Expanded). This will allow the flexible children "
//                         "to size themselves to less than the infinite remaining space they would otherwise be "
//                         "forced to take, and then will cause the RenderFlex to shrink-wrap the children "
//                         "rather than expanding to fit the maximum constraints provided by the parent."
//                     ),
//                     new ErrorDescription(
//                         "If this message did not help you determine the problem, consider using debugDumpRenderTree():\n"
//                         "  https://flutter.dev/debugging/#rendering-layer\n"
//                         "  http://api.flutter.dev/flutter/rendering/debugDumpRenderTree.html"
//                     ),
//                     describeForError("The affected RenderFlex is", DiagnosticsTreeStyle::ErrorProperty),
//                     new DiagnosticsProperty<dynamic>("The creator information is set to", debugCreator, DiagnosticsTreeStyle::ErrorProperty),
//                     ...addendum,
//                     new ErrorDescription(
//                         "If none of the above helps enough to fix this problem, please don't hesitate to file a bug:\n"
//                         "  https://github.com/flutter/flutter/issues/new?template=2_bug.yml"
//                     ),
//                 });
//                 return true;
//             }
//             child = childAfter(child);
//         }
//         return true;
//     }());
//     return result;
// }

RenderFlex::_LayoutSizes RenderFlex::_computeSizes(const BoxConstraints& constraints, const ChildLayouter& layoutChild) {
    assert(_debugHasNecessaryDirections);

    // Determine used flex factor, size inflexible items, calculate free space.
    int totalFlex = 0;
    double maxMainSize = _getMainSize(constraints.biggest());
    bool canFlex = std::isfinite(maxMainSize);

    double crossSize = 0.0;
    double allocatedSize = 0.0; // Sum of the sizes of the non-flexible children.
    std::shared_ptr<RenderBox> child = getFirstChild();
    std::shared_ptr<RenderBox> lastFlexChild = nullptr;
    bool stretched = _crossAxisAlignment == CrossAxisAlignment::STRETCH;
    while (child != nullptr) {
        FlexParentData* childParentData = static_cast<FlexParentData*>(child->parentData.get());
        int flex = _getFlex(child);
        if (flex > 0) {
            totalFlex += flex;
            lastFlexChild = child;
        } else {
            BoxConstraints innerConstraints;
            if (stretched) {
                if (_direction == Axis::HORIZONTAL) {
                    innerConstraints = BoxConstraints::tightFor(std::nullopt, constraints.maxHeight);
                } else {
                    innerConstraints = BoxConstraints::tightFor(constraints.maxWidth, std::nullopt);
                }
            } else {
                if (_direction == Axis::HORIZONTAL) {
                    innerConstraints = BoxConstraints(
                        /*minWidthArg=*/ 0.0,
                        /*maxWidthArg=*/ std::numeric_limits<double>::infinity(),
                        /*minHeightArg=*/ 0.0,
                        /*maxHeightArg=*/ constraints.maxHeight
                    );
                } else {
                    innerConstraints = BoxConstraints(
                        /*minWidthArg=*/ 0.0,
                        /*maxWidthArg=*/ constraints.maxWidth,
                        /*minHeightArg=*/ 0.0,
                        /*maxHeightArg=*/ std::numeric_limits<double>::infinity()
                    );
                }
            }
            Size childSize = layoutChild(child, innerConstraints);
            allocatedSize += _getMainSize(childSize);
            crossSize = std::max(crossSize, _getCrossSize(childSize));
        }
        assert(child->parentData() == childParentData);
        child = childParentData->nextSibling;
    }

    // Distribute free space to flexible children.
    double freeSpace = std::max(0.0, (canFlex ? maxMainSize : 0.0) - allocatedSize);
    double allocatedFlexSpace = 0.0;
    if (totalFlex > 0) {
        double spacePerFlex = canFlex ? (freeSpace / totalFlex) : std::numeric_limits<double>::quiet_NaN();
        child = getFirstChild();
        while (child != nullptr) {
            int flex = _getFlex(child);
            if (flex > 0) {
                double maxChildExtent;
                if (canFlex) {
                    if (child == lastFlexChild) {
                        maxChildExtent = freeSpace - allocatedFlexSpace;
                    } else {
                        maxChildExtent = spacePerFlex * flex;
                    }
                } else {
                    maxChildExtent = std::numeric_limits<double>::infinity();
                }
                double minChildExtent = _getFit(child) == FlexFit::TIGHT ? maxChildExtent : 0.0;
                assert(std::isfinite(minChildExtent));
                double minCrossSize = stretched ? _getCrossSize(constraints.biggest()) : 0.0;
                BoxConstraints innerConstraints;
                if (_direction == Axis::HORIZONTAL) {
                    innerConstraints = constraints.copyWith(
                        /*minWidthArg=*/ minChildExtent,
                        /*maxWidthArg=*/ maxChildExtent,
                        /*minHeightArg=*/ minCrossSize,
                        /*maxHeightArg=*/ std::nullopt
                    );
                } else {
                    innerConstraints = constraints.copyWith(
                        /*minWidthArg=*/ minCrossSize,
                        /*maxWidthArg=*/ std::nullopt,
                        /*minHeightArg=*/ minChildExtent,
                        /*maxHeightArg=*/ maxChildExtent
                    );
                }
                Size childSize = layoutChild(child, innerConstraints);
                double childMainSize = _getMainSize(childSize);
                assert(childMainSize <= maxChildExtent);
                allocatedSize += childMainSize;
                allocatedFlexSpace += maxChildExtent;
                crossSize = std::max(crossSize, _getCrossSize(childSize));
            }
            FlexParentData* childParentData = static_cast<FlexParentData*>(child->parentData.get());
            child = childParentData->nextSibling;
        }
    }

    double idealSize;
    if (mainAxisSize() == MainAxisSize::MAX && canFlex) {
        idealSize = maxMainSize;
    } else {
        idealSize = allocatedSize;
    }
    return _LayoutSizes{
        idealSize,
        crossSize,
        allocatedSize
    };
}

void RenderFlex::performLayout() {
    assert(_debugHasNecessaryDirections());
    
    auto boxConstraints = std::static_pointer_cast<const BoxConstraints>(constraints());
    assert(boxConstraints != nullptr);
    // [TODO] uncomment assert
    // assert([&]() {
    //     if (auto error = _debugCheckConstraints(constraints, true)) {
    //         throw *error;
    //     }
    //     return true;
    // }());

    const _LayoutSizes sizes = _computeSizes(
        *boxConstraints,
        ChildLayoutHelper::layoutChild
    );

    double allocatedSize = sizes.allocatedSize;
    double actualSize = sizes.mainSize;
    double crossSize = sizes.crossSize;
    double maxBaselineDistance = 0.0;

    if (_crossAxisAlignment == CrossAxisAlignment::BASELINE) {
        std::shared_ptr<RenderBox> child = getFirstChild();
        double maxSizeAboveBaseline = 0;
        double maxSizeBelowBaseline = 0;
        
        while (child) {
            assert(_textBaseline.has_value() && "Must specify textBaseline for baseline alignment");
            
            if (auto distance = child->getDistanceToBaseline(*_textBaseline, true)) {
                maxBaselineDistance = std::max(maxBaselineDistance, *distance);
                maxSizeAboveBaseline = std::max(*distance, maxSizeAboveBaseline);
                maxSizeBelowBaseline = std::max(
                    child->getSize().height() - *distance,
                    maxSizeBelowBaseline
                );
                crossSize = std::max(maxSizeAboveBaseline + maxSizeBelowBaseline, crossSize);
            }
            
            auto parentData = std::static_pointer_cast<FlexParentData>(child->parentData);
            child = parentData->nextSibling;
        }
    }

    // Align items along the main axis.
    switch (_direction) {
    case Axis::HORIZONTAL:
        setSize(boxConstraints->constrain(Size(actualSize, crossSize)));
        actualSize = getSize().width();
        crossSize = getSize().height();
        break;
    case Axis::VERTICAL:
        setSize(boxConstraints->constrain(Size(crossSize, actualSize)));
        actualSize = getSize().height();
        crossSize = getSize().width();
        break;
    }

    const double actualSizeDelta = actualSize - allocatedSize;
    _overflow = std::max(0.0, -actualSizeDelta);
    const double remainingSpace = std::max(0.0, actualSizeDelta);

    // Space calculation
    const auto [betweenSpace, leadingSpace] = [&]() -> std::pair<double, double> {
        switch (_mainAxisAlignment) {
            case MainAxisAlignment::START:
            case MainAxisAlignment::END:
            case MainAxisAlignment::CENTER: {
                return {0.0, 
                    _mainAxisAlignment == MainAxisAlignment::START ? 0.0 :
                    _mainAxisAlignment == MainAxisAlignment::END ? remainingSpace :
                    remainingSpace / 2.0};
            }    
            case MainAxisAlignment::SPACEBETWEEN: {
                return {getChildCount() > 1 ? remainingSpace / (getChildCount() - 1) : 0.0, 0.0};
            }    
            case MainAxisAlignment::SPACEAROUND: {
                return { 
                    getChildCount() > 0 ? remainingSpace / getChildCount() : 0.0,
                    getChildCount() > 0 ? remainingSpace / (getChildCount() * 2) : 0.0
                };
            }    
            case MainAxisAlignment::SPACEEVENLY: {
                const double baseSpace = getChildCount() > 0 ? remainingSpace / (getChildCount() + 1) : 0.0;
                return {baseSpace, baseSpace};
            }
            default: {
                assert(false && "Invalid MainAxisAlignment");
                return {0.0, 0.0};
            }
        }
    }();

    // flipMainAxis is used to decide whether to lay out
    // left-to-right/top-to-bottom (false), or right-to-left/bottom-to-top
    // (true). The _startIsTopLeft will return null if there's only one child
    // and the relevant direction is null, in which case we arbitrarily decide
    // to flip, but that doesn't have any detectable effect.
    const bool flipMainAxis = !startIsTopLeft(_direction, _textDirection, _verticalDirection).value_or(true);

    // Position elements
    double childMainPosition = flipMainAxis ? actualSize - leadingSpace : leadingSpace;

    std::shared_ptr<RenderBox> child = getFirstChild();
    while (child) {
        FlexParentData& parentData = static_cast<FlexParentData&>(*child->parentData);
        
        double childCrossPosition = 0.0;
        switch (_crossAxisAlignment) {
        case CrossAxisAlignment::START:
        case CrossAxisAlignment::END: {
            const bool isStartAligned = startIsTopLeft(flipAxis(_direction), 
                                                       _textDirection,
                                                       _verticalDirection) == 
                                      (_crossAxisAlignment == CrossAxisAlignment::START);
            childCrossPosition = isStartAligned ? 0.0 : crossSize - _getCrossSize(child->getSize());
        } break;
        
        case CrossAxisAlignment::CENTER:
            childCrossPosition = crossSize / 2.0 - _getCrossSize(child->getSize()) / 2.0;
            break;
            
        case CrossAxisAlignment::STRETCH:
            childCrossPosition = 0.0;
            break;
            
        case CrossAxisAlignment::BASELINE:
            if (_direction == Axis::HORIZONTAL) {
                if (auto distance = child->getDistanceToBaseline(*_textBaseline, true)) {
                    childCrossPosition = maxBaselineDistance - *distance;
                } else {
                    childCrossPosition = 0.0;
                }
            } else {
                childCrossPosition = 0.0;
            }
            break;
        }

        // Main axis positioning
        if (flipMainAxis) {
            childMainPosition -= _getMainSize(child->getSize());
        }

        parentData.offset = Offset(
            _direction == Axis::HORIZONTAL ? childMainPosition : childCrossPosition,
            _direction == Axis::HORIZONTAL ? childCrossPosition : childMainPosition
        );

        // Update position
        if (flipMainAxis) {
            childMainPosition -= betweenSpace;
        } else {
            childMainPosition += _getMainSize(child->getSize()) + betweenSpace;
        }

        child = parentData.nextSibling;
    }
}

bool RenderFlex::hitTestChildren(BoxHitTestResult& result, const Offset& position) {
    // FIXME: 若子组件数量庞大，线性遍历可能导致性能下降，可考虑空间划分优化
    return defaultHitTestChildren(result, position);
}

void RenderFlex::paint(PaintingContext& context, const Offset& offset) {
    if (!hasOverflow()) {
        defaultPaint(context, offset);
        return;
    }

    // There's no point in drawing the children if we're empty.
    if (getSize().isEmpty()) {
        return;
    }

    _clipRectLayer.setLayer(context.pushClipRect(
        needsCompositing(),
        offset,
        Rect(0, 0, getSize().width(), getSize().height()),
        [this](PaintingContext& ctx, const Offset& o) {
            defaultPaint(ctx, o);
        },
        _clipBehavior,
        _clipRectLayer.getLayer()
    ));

    assert(([&]() -> bool {
        if (!kReleaseMode) {
            std::vector<DiagnosticsNode> debugOverflowHints = {
                ErrorDescription("The overflowing RenderFlex has an orientation of " + 
                                axisToString(_direction)),
                ErrorDescription("The edge of the RenderFlex that is overflowing has been marked "
                                "in the rendering with a yellow and black striped pattern."),
                ErrorHint("Consider applying a flex factor to force children to fit."),
                ErrorHint("Consider clipping with ClipRect or using a scrollable container.")
            };

            // Simulate a child rect that overflows by the right amount. This child
            // rect is never used for drawing, just for determining the overflow
            // location and amount.
            Rect overflowChildRect;
            switch (_direction) {
            case Axis::Horizontal:
                overflowChildRect = Rect::MakeXYWH(0, 0, size().width() + _overflow, 0);
                break;
            case Axis::Vertical:
                overflowChildRect = Rect::MakeXYWH(0, 0, 0, size().height() + _overflow);
                break;
            }

            paintOverflowIndicator(
                context,
                offset,
                Rect::MakeXYWH(0, 0, size().width(), size().height()),
                overflowChildRect,
                debugOverflowHints
            );
        }
        return true;
    }()));
}

void RenderFlex::dispose() {
    _clipRectLayer.setLayer(nullptr);
    RenderBox::dispose();
}

std::optional<Rect> RenderFlex::describeApproximatePaintClip(RenderObject* child) const {
    switch (_clipBehavior) {
    case Clip::NONE:
        return std::nullopt;
    case Clip::HARD_EDGE:
    case Clip::ANTI_ALIAS:
    case Clip::ANTI_ALIAS_WITH_SAVE_LAYER:
        return hasOverflow() ? std::make_optional(Rect(0, 0, getSize().width(), getSize().height()))
                            : std::nullopt;
    }
    assert(false && "Invalid clip behavior");
    return std::nullopt;
}

std::string RenderFlex::toStringShort() {
    std::string header = RenderBox::toStringShort();
    
    if (!kReleaseMode) {
        // FIXME: 字符串拼接可能影响性能，建议使用预分配缓冲区
        if (hasOverflow()) {
            header.reserve(header.size() + 12);
            header += " OVERFLOWING";
        }
    }
    return header;
}

// [TODO] uncomment below, which depends on DiagnosticPropertiesBuilder
// void RenderFlex::debugFillProperties(DiagnosticPropertiesBuilder& properties) const {

//     RenderBox::debugFillProperties(properties);

//     properties.add(
//         DiagnosticProperty<Axis>(
//             "direction", 
//             _direction, 
//             DiagnosticLevel::Info
//         )
//     );

//     properties.add(
//         DiagnosticProperty<MainAxisAlignment>(
//             "mainAxisAlignment", 
//             _mainAxisAlignment,
//             DiagnosticLevel::Info
//         )
//     );

//     properties.add(
//         DiagnosticProperty<MainAxisSize>(
//             "mainAxisSize", 
//             _mainAxisSize,
//             DiagnosticLevel::Info
//         )
//     );

//     properties.add(
//         DiagnosticProperty<CrossAxisAlignment>(
//             "crossAxisAlignment", 
//             _crossAxisAlignment,
//             DiagnosticLevel::Info,
//             true  // 允许显示空值
//         )
//     );

//     if (_textDirection.has_value()) {
//         properties.add(
//             DiagnosticProperty<TextDirection>(
//                 "textDirection", 
//                 *_textDirection,
//                 DiagnosticLevel::Info
//             )
//         );
//     }

//     properties.add(
//         DiagnosticProperty<VerticalDirection>(
//             "verticalDirection", 
//             _verticalDirection,
//             DiagnosticLevel::Info,
//             false,
//             "verticalDirection.down"
//         )
//     );

//     if (_textBaseline.has_value()) {
//         properties.add(
//             DiagnosticProperty<TextBaseline>(
//                 "textBaseline", 
//                 *_textBaseline,
//                 DiagnosticLevel::Info
//             )
//         );
//     }
// }

std::shared_ptr<RenderBox> RenderFlex::getFirstChild() const {
    return firstChild_;
}

std::shared_ptr<RenderBox> RenderFlex::getLastChild() const {
    return lastChild_;
}

void RenderFlex::markNeedsLayout() {
    if (_layoutCacheStorage->clear() && RenderBox::getParent()) {
        RenderBox::markParentNeedsLayout();
        return;
    }
    RenderBox::markNeedsLayout();
}

} // namespace keels