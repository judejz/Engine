#ifndef SEARCH_FIELD_H
#define SEARCH_FIELD_H

#include <string>
#include <functional>
#include <memory>

#include "widget.h"
#include "text_field.h"
#include "colors.h"
#include "icons.h"
#include "localizations.h"
#include "restoration.h"

class CupertinoSearchTextField : public StatefulWidget {
public:
    CupertinoSearchTextField({
        Key key = Key(),
        std::shared_ptr<TextEditingController> controller = nullptr,
        std::function<void(std::string)> onChanged = nullptr,
        std::function<void(std::string)> onSubmitted = nullptr,
        TextStyle style = nullptr,
        std::string placeholder = "",
        TextStyle placeholderStyle = nullptr,
        BoxDecoration decoration = nullptr,
        Color backgroundColor = nullptr,
        BorderRadius borderRadius = nullptr,
        TextInputType keyboardType = TextInputType::text,
        EdgeInsetsGeometry padding = EdgeInsetsDirectional::fromSTEB(5.5, 8, 5.5, 8),
        Color itemColor = CupertinoColors::secondaryLabel,
        double itemSize = 20.0,
        EdgeInsetsGeometry prefixInsets = EdgeInsetsDirectional::fromSTEB(6, 0, 0, 3),
        Widget prefixIcon = Icon(CupertinoIcons::search),
        EdgeInsetsGeometry suffixInsets = EdgeInsetsDirectional::fromSTEB(0, 0, 5, 2),
        Icon suffixIcon = Icon(CupertinoIcons::xmark_circle_fill),
        OverlayVisibilityMode suffixMode = OverlayVisibilityMode::editing,
        std::function<void()> onSuffixTap = nullptr,
        std::string restorationId = "",
        std::shared_ptr<FocusNode> focusNode = nullptr,
        SmartQuotesType smartQuotesType = SmartQuotesType::enabled,
        SmartDashesType smartDashesType = SmartDashesType::enabled,
        bool enableIMEPersonalizedLearning = true,
        bool autofocus = false,
        std::function<void()> onTap = nullptr,
        bool autocorrect = true,
        bool enabled = true
    });

    std::shared_ptr<TextEditingController> get controller() const;
    std::function<void(std::string)> get onChanged() const;
    std::function<void(std::string)> get onSubmitted() const;
    TextStyle get style() const;
    std::string get placeholder() const;
    TextStyle get placeholderStyle() const;
    BoxDecoration get decoration() const;
    Color get backgroundColor() const;
    BorderRadius get borderRadius() const;
    TextInputType get keyboardType() const;
    EdgeInsetsGeometry get padding() const;
    Color get itemColor() const;
    double get itemSize() const;
    EdgeInsetsGeometry get prefixInsets() const;
    Widget get prefixIcon() const;
    EdgeInsetsGeometry get suffixInsets() const;
    Icon get suffixIcon() const;
    OverlayVisibilityMode get suffixMode() const;
    std::function<void()> get onSuffixTap() const;
    std::string get restorationId() const;
    std::shared_ptr<FocusNode> get focusNode() const;
    SmartQuotesType get smartQuotesType() const;
    SmartDashesType get smartDashesType() const;
    bool get enableIMEPersonalizedLearning() const;
    bool get autofocus() const;
    std::function<void()> get onTap() const;
    bool get autocorrect() const;
    bool get enabled() const;

protected:
    State<CupertinoSearchTextField> createState() override;

private:
    std::shared_ptr<TextEditingController> _controller;
    std::function<void(std::string)> _onChanged;
    std::function<void(std::string)> _onSubmitted;
    TextStyle _style;
    std::string _placeholder;
    TextStyle _placeholderStyle;
    BoxDecoration _decoration;
    Color _backgroundColor;
    BorderRadius _borderRadius;
    TextInputType _keyboardType;
    EdgeInsetsGeometry _padding;
    Color _itemColor;
    double _itemSize;
    EdgeInsetsGeometry _prefixInsets;
    Widget _prefixIcon;
    EdgeInsetsGeometry _suffixInsets;
    Icon _suffixIcon;
    OverlayVisibilityMode _suffixMode;
    std::function<void()> _onSuffixTap;
    std::string _restorationId;
    std::shared_ptr<FocusNode> _focusNode;
    SmartQuotesType _smartQuotesType;
    SmartDashesType _smartDashesType;
    bool _enableIMEPersonalizedLearning;
    bool _autofocus;
    std::function<void()> _onTap;
    bool _autocorrect;
    bool _enabled;
};

class _CupertinoSearchTextFieldState : public State<CupertinoSearchTextField>, public RestorationMixin {
public:
    void initState() override;
    void didUpdateWidget(CupertinoSearchTextField oldWidget) override;
    void restoreState(RestorationBucket oldBucket, bool initialRestore) override;
    void dispose() override;
    std::string get restorationId() override;
    Widget build(BuildContext context) override;

private:
    BorderRadius _kDefaultBorderRadius = BorderRadius::all(Radius::circular(9.0));
    std::shared_ptr<RestorableTextEditingController> _controller;
    std::shared_ptr<TextEditingController> _effectiveController;

    void _registerController();
    void _createLocalController(TextEditingValue value = TextEditingValue());
    void _defaultOnSuffixTap();
};

#endif // SEARCH_FIELD_H