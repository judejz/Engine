#ifndef PICKER_H
#define PICKER_H

#include <string>
#include <vector>
#include <memory>
#include <functional>

#include "widget.h"
#include "scroll_controller.h"
#include "list_wheel_scroll_view.h"
#include "theme.h"
#include "colors.h"
#include "haptic_feedback.h"
#include "semantics.h"

class CupertinoPicker : public StatefulWidget {
public:
    CupertinoPicker({
        Key key = Key(),
        double diameterRatio = _kDefaultDiameterRatio,
        Color backgroundColor = nullptr,
        double offAxisFraction = 0.0,
        bool useMagnifier = false,
        double magnification = 1.0,
        std::shared_ptr<FixedExtentScrollController> scrollController = nullptr,
        double squeeze = _kSqueeze,
        double itemExtent = 0.0,
        std::function<void(int)> onSelectedItemChanged = nullptr,
        std::vector<Widget> children = {},
        Widget selectionOverlay = CupertinoPickerDefaultSelectionOverlay(),
        bool looping = false
    });

    CupertinoPicker.builder({
        Key key = Key(),
        double diameterRatio = _kDefaultDiameterRatio,
        Color backgroundColor = nullptr,
        double offAxisFraction = 0.0,
        bool useMagnifier = false,
        double magnification = 1.0,
        std::shared_ptr<FixedExtentScrollController> scrollController = nullptr,
        double squeeze = _kSqueeze,
        double itemExtent = 0.0,
        std::function<void(int)> onSelectedItemChanged = nullptr,
        std::function<Widget(BuildContext, int)> itemBuilder = nullptr,
        int childCount = 0,
        Widget selectionOverlay = CupertinoPickerDefaultSelectionOverlay()
    });

    double get diameterRatio() const;
    Color get backgroundColor() const;
    double get offAxisFraction() const;
    bool get useMagnifier() const;
    double get magnification() const;
    std::shared_ptr<FixedExtentScrollController> get scrollController() const;
    double get itemExtent() const;
    double get squeeze() const;
    std::function<void(int)> get onSelectedItemChanged() const;
    std::shared_ptr<ListWheelChildDelegate> get childDelegate() const;
    Widget get selectionOverlay() const;

protected:
    State<CupertinoPicker> createState() override;

private:
    static const double _kDefaultDiameterRatio = 1.07;
    static const double _kDefaultPerspective = 0.003;
    static const double _kSqueeze = 1.45;
    static const double _kOverAndUnderCenterOpacity = 0.447;

    double _diameterRatio;
    Color _backgroundColor;
    double _offAxisFraction;
    bool _useMagnifier;
    double _magnification;
    std::shared_ptr<FixedExtentScrollController> _scrollController;
    double _itemExtent;
    double _squeeze;
    std::function<void(int)> _onSelectedItemChanged;
    std::shared_ptr<ListWheelChildDelegate> _childDelegate;
    Widget _selectionOverlay;
};

class _CupertinoPickerState : public State<CupertinoPicker> {
public:
    void initState() override;
    void didUpdateWidget(CupertinoPicker oldWidget) override;
    void dispose() override;
    Widget build(BuildContext context) override;

private:
    int _lastHapticIndex;
    std::shared_ptr<FixedExtentScrollController> _controller;

    void _handleSelectedItemChanged(int index);
    Widget _buildSelectionOverlay(Widget selectionOverlay);
};

class CupertinoPickerDefaultSelectionOverlay : public StatelessWidget {
public:
    CupertinoPickerDefaultSelectionOverlay({
        Key key = Key(),
        Color background = CupertinoColors::tertiarySystemFill,
        bool capStartEdge = true,
        bool capEndEdge = true
    });

    bool get capStartEdge() const;
    bool get capEndEdge() const;
    Color get background() const;

protected:
    Widget build(BuildContext context) override;

private:
    static const double _defaultSelectionOverlayHorizontalMargin = 9;
    static const double _defaultSelectionOverlayRadius = 8;

    bool _capStartEdge;
    bool _capEndEdge;
    Color _background;
};

class _CupertinoPickerSemantics : public SingleChildRenderObjectWidget {
public:
    _CupertinoPickerSemantics({
        Widget child = nullptr,
        std::shared_ptr<FixedExtentScrollController> scrollController = nullptr
    });

    std::shared_ptr<FixedExtentScrollController> get scrollController() const;

protected:
    RenderObject createRenderObject(BuildContext context) override;
    void updateRenderObject(BuildContext context, RenderObject renderObject) override;

private:
    std::shared_ptr<FixedExtentScrollController> _scrollController;
};

class _RenderCupertinoPickerSemantics : public RenderProxyBox {
public:
    _RenderCupertinoPickerSemantics(std::shared_ptr<FixedExtentScrollController> controller, TextDirection textDirection);

    std::shared_ptr<FixedExtentScrollController> get controller() const;
    void set controller(std::shared_ptr<FixedExtentScrollController> value);

    TextDirection get textDirection() const;
    void set textDirection(TextDirection value);

protected:
    void describeSemanticsConfiguration(SemanticsConfiguration config) override;
    void assembleSemanticsNode(SemanticsNode node, SemanticsConfiguration config, std::vector<SemanticsNode> children) override;
    void dispose() override;

private:
    void _updateController(std::shared_ptr<FixedExtentScrollController> oldValue, std::shared_ptr<FixedExtentScrollController> value);
    void _handleIncrease();
    void _handleDecrease();
    void _handleScrollUpdate();

    std::shared_ptr<FixedExtentScrollController> _controller;
    TextDirection _textDirection;
    int _currentIndex;
};

#endif // PICKER_H