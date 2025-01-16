#include "picker.h"

CupertinoPicker::CupertinoPicker({
    Key key,
    double diameterRatio,
    Color backgroundColor,
    double offAxisFraction,
    bool useMagnifier,
    double magnification,
    std::shared_ptr<FixedExtentScrollController> scrollController,
    double squeeze,
    double itemExtent,
    std::function<void(int)> onSelectedItemChanged,
    std::vector<Widget> children,
    Widget selectionOverlay,
    bool looping
}) : StatefulWidget(key),
    _diameterRatio(diameterRatio),
    _backgroundColor(backgroundColor),
    _offAxisFraction(offAxisFraction),
    _useMagnifier(useMagnifier),
    _magnification(magnification),
    _scrollController(scrollController),
    _itemExtent(itemExtent),
    _squeeze(squeeze),
    _onSelectedItemChanged(onSelectedItemChanged),
    _childDelegate(looping
        ? std::make_shared<ListWheelChildLoopingListDelegate>(children)
        : std::make_shared<ListWheelChildListDelegate>(children)),
    _selectionOverlay(selectionOverlay) {}

CupertinoPicker::CupertinoPicker.builder({
    Key key,
    double diameterRatio,
    Color backgroundColor,
    double offAxisFraction,
    bool useMagnifier,
    double magnification,
    std::shared_ptr<FixedExtentScrollController> scrollController,
    double squeeze,
    double itemExtent,
    std::function<void(int)> onSelectedItemChanged,
    std::function<Widget(BuildContext, int)> itemBuilder,
    int childCount,
    Widget selectionOverlay
}) : StatefulWidget(key),
    _diameterRatio(diameterRatio),
    _backgroundColor(backgroundColor),
    _offAxisFraction(offAxisFraction),
    _useMagnifier(useMagnifier),
    _magnification(magnification),
    _scrollController(scrollController),
    _itemExtent(itemExtent),
    _squeeze(squeeze),
    _onSelectedItemChanged(onSelectedItemChanged),
    _childDelegate(std::make_shared<ListWheelChildBuilderDelegate>(itemBuilder, childCount)),
    _selectionOverlay(selectionOverlay) {}

double CupertinoPicker::get diameterRatio() const {
    return _diameterRatio;
}

Color CupertinoPicker::get backgroundColor() const {
    return _backgroundColor;
}

double CupertinoPicker::get offAxisFraction() const {
    return _offAxisFraction;
}

bool CupertinoPicker::get useMagnifier() const {
    return _useMagnifier;
}

double CupertinoPicker::get magnification() const {
    return _magnification;
}

std::shared_ptr<FixedExtentScrollController> CupertinoPicker::get scrollController() const {
    return _scrollController;
}

double CupertinoPicker::get itemExtent() const {
    return _itemExtent;
}

double CupertinoPicker::get squeeze() const {
    return _squeeze;
}

std::function<void(int)> CupertinoPicker::get onSelectedItemChanged() const {
    return _onSelectedItemChanged;
}

std::shared_ptr<ListWheelChildDelegate> CupertinoPicker::get childDelegate() const {
    return _childDelegate;
}

Widget CupertinoPicker::get selectionOverlay() const {
    return _selectionOverlay;
}

State<CupertinoPicker> CupertinoPicker::createState() {
    return _CupertinoPickerState();
}

void _CupertinoPickerState::initState() {
    if (widget.scrollController == nullptr) {
        _controller = std::make_shared<FixedExtentScrollController>();
    }
}

void _CupertinoPickerState::didUpdateWidget(CupertinoPicker oldWidget) {
    if (widget.scrollController != nullptr && oldWidget.scrollController == nullptr) {
        _controller->dispose();
        _controller = nullptr;
    } else if (widget.scrollController == nullptr && oldWidget.scrollController != nullptr) {
        _controller = std::make_shared<FixedExtentScrollController>();
    }
}

void _CupertinoPickerState::dispose() {
    _controller->dispose();
    State<CupertinoPicker>::dispose();
}

void _CupertinoPickerState::_handleSelectedItemChanged(int index) {
    bool hasSuitableHapticHardware = defaultTargetPlatform == TargetPlatform::iOS;
    if (hasSuitableHapticHardware && index != _lastHapticIndex) {
        _lastHapticIndex = index;
        HapticFeedback::selectionClick();
    }

    if (widget.onSelectedItemChanged != nullptr) {
        widget.onSelectedItemChanged(index);
    }
}

Widget _CupertinoPickerState::_buildSelectionOverlay(Widget selectionOverlay) {
    double height = widget.itemExtent * widget.magnification;

    return IgnorePointer(
        child: Center(
            child: ConstrainedBox(
                constraints: BoxConstraints::expand(height: height),
                child: selectionOverlay
            )
        )
    );
}

Widget _CupertinoPickerState::build(BuildContext context) {
    TextStyle textStyle = CupertinoTheme::of(context)->textTheme->pickerTextStyle;
    Color resolvedBackgroundColor = CupertinoDynamicColor::maybeResolve(widget.backgroundColor, context);

    Widget result = DefaultTextStyle(
        style: textStyle->copyWith(color: CupertinoDynamicColor::maybeResolve(textStyle->color, context)),
        child: Stack(
            children: {
                Positioned::fill(
                    child: _CupertinoPickerSemantics(
                        scrollController: widget.scrollController != nullptr ? widget.scrollController : _controller,
                        child: ListWheelScrollView::useDelegate(
                            controller: widget.scrollController != nullptr ? widget.scrollController : _controller,
                            physics: FixedExtentScrollPhysics(),
                            diameterRatio: widget.diameterRatio,
                            offAxisFraction: widget.offAxisFraction,
                            useMagnifier: widget.useMagnifier,
                            magnification: widget.magnification,
                            overAndUnderCenterOpacity: _kOverAndUnderCenterOpacity,
                            itemExtent: widget.itemExtent,
                            squeeze: widget.squeeze,
                            onSelectedItemChanged: _handleSelectedItemChanged,
                            childDelegate: widget.childDelegate
                        )
                    )
                ),
                widget.selectionOverlay != nullptr ? _buildSelectionOverlay(widget.selectionOverlay) : nullptr
            }
        )
    );

    return DecoratedBox(
        decoration: BoxDecoration(color: resolvedBackgroundColor),
        child: result
    );
}

CupertinoPickerDefaultSelectionOverlay::CupertinoPickerDefaultSelectionOverlay({
    Key key,
    Color background,
    bool capStartEdge,
    bool capEndEdge
}) : StatelessWidget(key),
    _background(background),
    _capStartEdge(capStartEdge),
    _capEndEdge(capEndEdge) {}

bool CupertinoPickerDefaultSelectionOverlay::get capStartEdge() const {
    return _capStartEdge;
}

bool CupertinoPickerDefaultSelectionOverlay::get capEndEdge() const {
    return _capEndEdge;
}

Color CupertinoPickerDefaultSelectionOverlay::get background() const {
    return _background;
}

Widget CupertinoPickerDefaultSelectionOverlay::build(BuildContext context) {
    Radius radius = Radius::circular(_defaultSelectionOverlayRadius);

    return Container(
        margin: EdgeInsetsDirectional::only(
            start: _capStartEdge ? _defaultSelectionOverlayHorizontalMargin : 0,
            end: _capEndEdge ? _defaultSelectionOverlayHorizontalMargin : 0
        ),
        decoration: BoxDecoration(
            borderRadius: BorderRadiusDirectional::horizontal(
                start: _capStartEdge ? radius : Radius::zero,
                end: _capEndEdge ? radius : Radius::zero
            ),
            color: CupertinoDynamicColor::resolve(_background, context)
        )
    );
}

_CupertinoPickerSemantics::_CupertinoPickerSemantics({
    Widget child,
    std::shared_ptr<FixedExtentScrollController> scrollController
}) : SingleChildRenderObjectWidget(child),
    _scrollController(scrollController) {}

std::shared_ptr<FixedExtentScrollController> _CupertinoPickerSemantics::get scrollController() const {
    return _scrollController;
}

RenderObject _CupertinoPickerSemantics::createRenderObject(BuildContext context) {
    return _RenderCupertinoPickerSemantics(_scrollController, Directionality::of(context));
}

void _CupertinoPickerSemantics::updateRenderObject(BuildContext context, RenderObject renderObject) {
    _RenderCupertinoPickerSemantics* semanticsRenderObject = static_cast<_RenderCupertinoPickerSemantics*>(renderObject);
    semanticsRenderObject->textDirection = Directionality::of(context);
    semanticsRenderObject->controller = _scrollController;
}

_RenderCupertinoPickerSemantics::_RenderCupertinoPickerSemantics(
    std::shared_ptr<FixedExtentScrollController> controller,
    TextDirection textDirection
) : RenderProxyBox(),
    _controller(controller),
    _textDirection(textDirection),
    _currentIndex(controller->initialItem) {
    _controller->addListener(_handleScrollUpdate);
}

std::shared_ptr<FixedExtentScrollController> _RenderCupertinoPickerSemantics::get controller() const {
    return _controller;
}

void _RenderCupertinoPickerSemantics::set controller(std::shared_ptr<FixedExtentScrollController> value) {
    _updateController(_controller, value);
}

TextDirection _RenderCupertinoPickerSemantics::get textDirection() const {
    return _textDirection;
}

void _RenderCupertinoPickerSemantics::set textDirection(TextDirection value) {
    if (_textDirection == value) {
        return;
    }
    _textDirection = value;
    markNeedsSemanticsUpdate();
}

void _RenderCupertinoPickerSemantics::_updateController(
    std::shared_ptr<FixedExtentScrollController> oldValue,
    std::shared_ptr<FixedExtentScrollController> value
) {
    if (value == oldValue) {
        return;
    }
    if (oldValue != nullptr) {
        oldValue->removeListener(_handleScrollUpdate);
    } else {
        _currentIndex = value->initialItem;
    }
    value->addListener(_handleScrollUpdate);
    _controller = value;
}

void _RenderCupertinoPickerSemantics::_handleIncrease() {
    _controller->jumpToItem(_currentIndex + 1);
}

void _RenderCupertinoPickerSemantics::_handleDecrease() {
    _controller->jumpToItem(_currentIndex - 1);
}

void _RenderCupertinoPickerSemantics::_handleScrollUpdate() {
    if (_controller->selectedItem == _currentIndex) {
        return;
    }
    _currentIndex = _controller->selectedItem;
    markNeedsSemanticsUpdate();
}

void _RenderCupertinoPickerSemantics::describeSemanticsConfiguration(SemanticsConfiguration config) {
    RenderProxyBox::describeSemanticsConfiguration(config);
    config.isSemanticBoundary = true;
    config.textDirection = _textDirection;
}

void _RenderCupertinoPickerSemantics::assembleSemanticsNode(
    SemanticsNode node,
    SemanticsConfiguration config,
    std::vector<SemanticsNode> children
) {
    if (children.empty()) {
        return RenderProxyBox::assembleSemanticsNode(node, config, children);
    }
    SemanticsNode scrollable = children.front();
    std::map<int, SemanticsNode> indexedChildren;
    scrollable.visitChildren([&indexedChildren](SemanticsNode child) {
        indexedChildren[child.indexInParent] = child;
        return true;
    });
    if (indexedChildren[_currentIndex] == nullptr) {
        return node.updateWith(config);
    }
    config.value = indexedChildren[_currentIndex]->label;
    SemanticsNode* previousChild = indexedChildren[_currentIndex - 1];
    SemanticsNode* nextChild = indexedChildren[_currentIndex + 1];
    if (nextChild != nullptr) {
        config.increasedValue = nextChild->label;
        config.onIncrease = _handleIncrease;
    }
    if (previousChild != nullptr) {
        config.decreasedValue = previousChild->label;
        config.onDecrease = _handleDecrease;
    }
    node.updateWith(config);
}

void _RenderCupertinoPickerSemantics::dispose() {
    RenderProxyBox::dispose();
    _controller->removeListener(_handleScrollUpdate);
}