#include "search_field.h"

CupertinoSearchTextField::CupertinoSearchTextField({
    Key key,
    std::shared_ptr<TextEditingController> controller,
    std::function<void(std::string)> onChanged,
    std::function<void(std::string)> onSubmitted,
    TextStyle style,
    std::string placeholder,
    TextStyle placeholderStyle,
    BoxDecoration decoration,
    Color backgroundColor,
    BorderRadius borderRadius,
    TextInputType keyboardType,
    EdgeInsetsGeometry padding,
    Color itemColor,
    double itemSize,
    EdgeInsetsGeometry prefixInsets,
    Widget prefixIcon,
    EdgeInsetsGeometry suffixInsets,
    Icon suffixIcon,
    OverlayVisibilityMode suffixMode,
    std::function<void()> onSuffixTap,
    std::string restorationId,
    std::shared_ptr<FocusNode> focusNode,
    SmartQuotesType smartQuotesType,
    SmartDashesType smartDashesType,
    bool enableIMEPersonalizedLearning,
    bool autofocus,
    std::function<void()> onTap,
    bool autocorrect,
    bool enabled
}) : StatefulWidget(key),
    _controller(controller),
    _onChanged(onChanged),
    _onSubmitted(onSubmitted),
    _style(style),
    _placeholder(placeholder),
    _placeholderStyle(placeholderStyle),
    _decoration(decoration),
    _backgroundColor(backgroundColor),
    _borderRadius(borderRadius),
    _keyboardType(keyboardType),
    _padding(padding),
    _itemColor(itemColor),
    _itemSize(itemSize),
    _prefixInsets(prefixInsets),
    _prefixIcon(prefixIcon),
    _suffixInsets(suffixInsets),
    _suffixIcon(suffixIcon),
    _suffixMode(suffixMode),
    _onSuffixTap(onSuffixTap),
    _restorationId(restorationId),
    _focusNode(focusNode),
    _smartQuotesType(smartQuotesType),
    _smartDashesType(smartDashesType),
    _enableIMEPersonalizedLearning(enableIMEPersonalizedLearning),
    _autofocus(autofocus),
    _onTap(onTap),
    _autocorrect(autocorrect),
    _enabled(enabled) {}

std::shared_ptr<TextEditingController> CupertinoSearchTextField::get controller() const {
    return _controller;
}

std::function<void(std::string)> CupertinoSearchTextField::get onChanged() const {
    return _onChanged;
}

std::function<void(std::string)> CupertinoSearchTextField::get onSubmitted() const {
    return _onSubmitted;
}

TextStyle CupertinoSearchTextField::get style() const {
    return _style;
}

std::string CupertinoSearchTextField::get placeholder() const {
    return _placeholder;
}

TextStyle CupertinoSearchTextField::get placeholderStyle() const {
    return _placeholderStyle;
}

BoxDecoration CupertinoSearchTextField::get decoration() const {
    return _decoration;
}

Color CupertinoSearchTextField::get backgroundColor() const {
    return _backgroundColor;
}

BorderRadius CupertinoSearchTextField::get borderRadius() const {
    return _borderRadius;
}

TextInputType CupertinoSearchTextField::get keyboardType() const {
    return _keyboardType;
}

EdgeInsetsGeometry CupertinoSearchTextField::get padding() const {
    return _padding;
}

Color CupertinoSearchTextField::get itemColor() const {
    return _itemColor;
}

double CupertinoSearchTextField::get itemSize() const {
    return _itemSize;
}

EdgeInsetsGeometry CupertinoSearchTextField::get prefixInsets() const {
    return _prefixInsets;
}

Widget CupertinoSearchTextField::get prefixIcon() const {
    return _prefixIcon;
}

EdgeInsetsGeometry CupertinoSearchTextField::get suffixInsets() const {
    return _suffixInsets;
}

Icon CupertinoSearchTextField::get suffixIcon() const {
    return _suffixIcon;
}

OverlayVisibilityMode CupertinoSearchTextField::get suffixMode() const {
    return _suffixMode;
}

std::function<void()> CupertinoSearchTextField::get onSuffixTap() const {
    return _onSuffixTap;
}

std::string CupertinoSearchTextField::get restorationId() const {
    return _restorationId;
}

std::shared_ptr<FocusNode> CupertinoSearchTextField::get focusNode() const {
    return _focusNode;
}

SmartQuotesType CupertinoSearchTextField::get smartQuotesType() const {
    return _smartQuotesType;
}

SmartDashesType CupertinoSearchTextField::get smartDashesType() const {
    return _smartDashesType;
}

bool CupertinoSearchTextField::get enableIMEPersonalizedLearning() const {
    return _enableIMEPersonalizedLearning;
}

bool CupertinoSearchTextField::get autofocus() const {
    return _autofocus;
}

std::function<void()> CupertinoSearchTextField::get onTap() const {
    return _onTap;
}

bool CupertinoSearchTextField::get autocorrect() const {
    return _autocorrect;
}

bool CupertinoSearchTextField::get enabled() const {
    return _enabled;
}

State<CupertinoSearchTextField> CupertinoSearchTextField::createState() {
    return _CupertinoSearchTextFieldState();
}

void _CupertinoSearchTextFieldState::initState() {
    if (widget.controller == nullptr) {
        _createLocalController();
    }
}

void _CupertinoSearchTextFieldState::didUpdateWidget(CupertinoSearchTextField oldWidget) {
    if (widget.controller == nullptr && oldWidget.controller != nullptr) {
        _createLocalController(oldWidget.controller->value);
    } else if (widget.controller != nullptr && oldWidget.controller == nullptr) {
        unregisterFromRestoration(_controller);
        _controller->dispose();
        _controller = nullptr;
    }
}

void _CupertinoSearchTextFieldState::restoreState(RestorationBucket oldBucket, bool initialRestore) {
    if (_controller != nullptr) {
        _registerController();
    }
}

void _CupertinoSearchTextFieldState::dispose() {
    if (widget.controller == nullptr) {
        _controller->dispose();
    }
    State<CupertinoSearchTextField>::dispose();
}

void _CupertinoSearchTextFieldState::_registerController() {
    registerForRestoration(_controller, "controller");
}

void _CupertinoSearchTextFieldState::_createLocalController(TextEditingValue value) {
    _controller = value == TextEditingValue()
        ? std::make_shared<RestorableTextEditingController>()
        : std::make_shared<RestorableTextEditingController>(value);
    if (!restorePending) {
        _registerController();
    }
}

std::string _CupertinoSearchTextFieldState::get restorationId() {
    return widget.restorationId;
}

void _CupertinoSearchTextFieldState::_defaultOnSuffixTap() {
    bool textChanged = _effectiveController->text().isNotEmpty();
    _effectiveController->clear();
    if (widget.onChanged != nullptr && textChanged) {
        widget.onChanged(_effectiveController->text());
    }
}

Widget _CupertinoSearchTextFieldState::build(BuildContext context) {
    std::string placeholder = widget.placeholder.empty()
        ? CupertinoLocalizations::of(context)->searchTextFieldPlaceholderLabel()
        : widget.placeholder;

    TextStyle placeholderStyle = widget.placeholderStyle == nullptr
        ? TextStyle(color: CupertinoColors::systemGrey)
        : widget.placeholderStyle;

    double scaledIconSize = MediaQuery::textScalerOf(context)->scale(widget.itemSize);

    BoxDecoration decoration = widget.decoration == nullptr
        ? BoxDecoration(
            color: widget.backgroundColor == nullptr
                ? CupertinoColors::tertiarySystemFill
                : widget.backgroundColor,
            borderRadius: widget.borderRadius == nullptr
                ? _kDefaultBorderRadius
                : widget.borderRadius
          )
        : widget.decoration;

    IconThemeData iconThemeData = IconThemeData(
        color: CupertinoDynamicColor::resolve(widget.itemColor, context),
        size: scaledIconSize
    );

    Widget prefix = Padding(
        padding: widget.prefixInsets,
        child: IconTheme(
            data: iconThemeData,
            child: widget.prefixIcon
        )
    );

    Widget suffix = Padding(
        padding: widget.suffixInsets,
        child: CupertinoButton(
            onPressed: widget.onSuffixTap == nullptr
                ? _defaultOnSuffixTap
                : widget.onSuffixTap,
            minSize: 0,
            padding: EdgeInsets::zero(),
            child: IconTheme(
                data: iconThemeData,
                child: widget.suffixIcon
            )
        )
    );

    return CupertinoTextField(
        controller: _effectiveController,
        decoration: decoration,
        style: widget.style,
        prefix: prefix,
        suffix: suffix,
        keyboardType: widget.keyboardType,
        onTap: widget.onTap,
        enabled: widget.enabled,
        suffixMode: widget.suffixMode,
        placeholder: placeholder,
        placeholderStyle: placeholderStyle,
        padding: widget.padding,
        onChanged: widget.onChanged,
        onSubmitted: widget.onSubmitted,
        focusNode: widget.focusNode,
        autofocus: widget.autofocus,
        autocorrect: widget.autocorrect,
        smartQuotesType: widget.smartQuotesType,
        smartDashesType: widget.smartDashesType,
        enableIMEPersonalizedLearning: widget.enableIMEPersonalizedLearning,
        textInputAction: TextInputAction::search
    );
}