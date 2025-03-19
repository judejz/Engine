#include "text_span.h"

#include <cassert>
#include <codecvt>
#include <sstream>
#include <unicode/unistr.h>
#include <unordered_set>

#include "flutter/lib/painting/text_style.h"

namespace keels {

TextSpan::TextSpan(const std::optional<std::string>& text,
                   const std::optional<std::vector<std::shared_ptr<InlineSpan>>>& children,
                   const std::optional<std::shared_ptr<TextStyle>>& style,
                   std::shared_ptr<GestureRecognizer> recognizer,
                   const std::optional<MouseCursor>& mouseCursor,
                   std::function<void(const PointerEnterEvent&)> onEnter,
                   std::function<void(const PointerExitEvent&)> onExit,
                   const std::optional<std::string>& semanticsLabel,
                   const std::shared_ptr<Locale> locale,
                   const std::optional<bool>& spellOut)
    : InlineSpan(style),
      text_(text),
      children_(children),
      recognizer_(recognizer),
      mouseCursor_(mouseCursor.value_or(recognizer ? SystemMouseCursor::click() : MouseCursor::defer())),
      onEnter_(onEnter),
      onExit_(onExit),
      semanticsLabel_(semanticsLabel),
      locale_(locale),
      spellOut_(spellOut) {
    assert(!(!text_.has_value() && semanticsLabel_.has_value()));
}

void TextSpan::handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry<HitTestTarget>& entry) {
    if (event && event->getType() == PointerEventType::kPointerDown && recognizer_) {
        std::shared_ptr<PointerDownEvent> downEvent =
            std::static_pointer_cast<PointerDownEvent>(event);
        recognizer_->addPointer(downEvent);
    }
}

void TextSpan::build(ParagraphBuilder& builder, const TextScaler& textScaler,
                     const std::vector<PlaceholderDimensions>& dimensions) {
    assert(debugAssertIsValid());

    auto& style = this->style();
    bool hasStyle = style.has_value() && style.value() != nullptr;
    if (hasStyle) {
        builder.pushStyle(style.value()->getTextStyle(textScaler));
    }
    if (text().has_value()) {
        // [TODO] support try catch
        // try {
            // [TODO] std::codecvt_utf8_utf16 is deprecated. Use a general third-party utf16 library instead.
            #pragma GCC diagnostic push
            #pragma GCC diagnostic ignored "-Wdeprecated-declarations"
            std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> convert{};
            auto u16Text = convert.from_bytes(text().value());
            #pragma GCC diagnostic pop

            builder.addText(u16Text);
        // } on ArgumentError catch (exception, stack) {
        //     FlutterError.reportError(FlutterErrorDetails(
        //         exception: exception,
        //         stack: stack,
        //         library: 'painting library',
        //         context: ErrorDescription('while building a TextSpan'),
        //         silent: true,
        //     ));
        //     // Use a Unicode replacement character as a substitute for invalid text.
        //     builder.addText('\uFFFD');
        // }
    }
    auto& children = this->children();
    if (children.has_value()) {
        for (const auto& child : children.value()) {
            if (child != nullptr) {
                child->build(builder, textScaler, dimensions);
            }
        }
    }
    if (hasStyle) {
        builder.pop();
    }
}

bool TextSpan::visitChildren(const InlineSpanVisitor& visitor) const {
    if (text_.has_value() && !visitor(std::make_shared<TextSpan>(*this))) {
        return false;
    }
    if (children_.has_value()) {
        for (const auto& child : children_.value()) {
            if (!child->visitChildren(visitor)) {
                return false;
            }
        }
    }
    return true;
}

bool TextSpan::visitDirectChildren(const InlineSpanVisitor& visitor) const {
    if (children_.has_value()) {
        for (const auto& child : children_.value()) {
            if (!visitor(child)) {
                return false;
            }
        }
    }
    return true;
}

std::shared_ptr<InlineSpan> TextSpan::getSpanForPosition(const TextPosition& position) const {
    return InlineSpan::getSpanForPosition(position);
}

std::shared_ptr<InlineSpan> TextSpan::getSpanForPositionVisitor(const TextPosition& position, Accumulator& offset) const {
    if (!text_.has_value() || text_->empty()) return nullptr;
    int targetOffset = position.getOffset();
    int endOffset = offset.value() + text_->length();
    if ((offset.value() == targetOffset) ||
        (offset.value() < targetOffset && targetOffset < endOffset) ||
        (endOffset == targetOffset)) {
        return std::make_shared<TextSpan>(*this);
    }
    offset.increment(text_->length());
    return nullptr;
}

std::string TextSpan::toPlainText(bool includeSemanticsLabels, bool includePlaceholders) const {
    std::ostringstream buffer;
    computeToPlainText(buffer, includeSemanticsLabels, includePlaceholders);
    return buffer.str();
}

std::vector<InlineSpanSemanticsInformation> TextSpan::getSemanticsInformation() const {
    std::vector<InlineSpanSemanticsInformation> collector;
    computeSemanticsInformation(collector);
    return collector;
}

void TextSpan::computeSemanticsInformation(
    std::vector<InlineSpanSemanticsInformation>& collector) const {
    
    std::shared_ptr<Locale> locale = nullptr;
    computeSemanticsInformation(collector, locale);
}

void TextSpan::computeSemanticsInformation(
    std::vector<InlineSpanSemanticsInformation>& collector,
    std::shared_ptr<Locale>& inheritedLocal,
    bool inheritedSpellOut) const {

    assert(debugAssertIsValid());
    std::shared_ptr<Locale> effectiveLocale = locale_ ? locale_ : inheritedLocal;
    bool effectiveSpellOut = spellOut_.has_value() ? spellOut_.value() : inheritedSpellOut;
    if (text_.has_value()) {
        int textLength = semanticsLabel_.has_value() ? semanticsLabel_->length() : text_->length();
        std::vector<std::shared_ptr<StringAttribute>> attributes;
        if (effectiveSpellOut && textLength > 0) {
            attributes.push_back(std::make_shared<SpellOutStringAttribute>(TextRange(0, textLength)));
        }
        if (effectiveLocale && textLength > 0) {
            attributes.push_back(std::make_shared<LocaleStringAttribute>(TextRange(0, textLength), *effectiveLocale));
        }
        collector.emplace_back(*text_, false, semanticsLabel_, attributes, recognizer_);
    }
    if (children_.has_value()) {
        for (const auto& child : children_.value()) {
            child->computeSemanticsInformation(collector, inheritedLocal, inheritedSpellOut);
        }
    }
}

void TextSpan::computeToPlainText(std::ostringstream& buffer, bool includeSemanticsLabels, bool includePlaceholders) const {
    assert(debugAssertIsValid());
    if (semanticsLabel_.has_value() && includeSemanticsLabels) {
        buffer << *semanticsLabel_;
    } else if (text_.has_value()) {
        buffer << *text_;
    }
    if (children_.has_value()) {
        for (const auto& child : children_.value()) {
            child->computeToPlainText(buffer, includeSemanticsLabels, includePlaceholders); // Access via public method
        }
    }
}

int TextSpan::codeUnitAt(int index) const {
    return InlineSpan::codeUnitAt(index);
}

int TextSpan::codeUnitAtVisitor(int index, Accumulator& offset) const {
    if (!text_.has_value()) return -1;
    size_t localOffset = static_cast<size_t>(index - offset.value());
    assert(localOffset >= 0);
    offset.increment(text_->length());
    return localOffset < text_->length() ? static_cast<int>((*text_)[localOffset]) : -1;
}

bool TextSpan::debugAssertIsValid() const {
    if (children_.has_value()) {
        for (const auto& child : children_.value()) {
            assert(child->debugAssertIsValid());
        }
    }
    return InlineSpan::debugAssertIsValid();
}

RenderComparison TextSpan::compareTo(const InlineSpan& other) const {
    if (this == &other) return RenderComparison::IDENTICAL;
    if (getType() != other.getType()) return RenderComparison::LAYOUT;
    const TextSpan* otherSpan = static_cast<const TextSpan*>(&other);
    if (text_ != otherSpan->text_ ||
        (children_.has_value() != otherSpan->children_.has_value()) ||
        (children_.has_value() && children_->size() != otherSpan->children_->size()) ||
        style().has_value() != otherSpan->style().has_value()) {
        return RenderComparison::LAYOUT;
    }
    RenderComparison result = recognizer_ == otherSpan->recognizer_ ? RenderComparison::IDENTICAL : RenderComparison::METADATA;
    if (style().has_value()) {
        RenderComparison styleComp = RenderComparison::IDENTICAL; // Placeholder
        if (styleComp > result) result = styleComp;
        if (result == RenderComparison::LAYOUT) return result;
    }
    if (children_.has_value()) {
        for (size_t i = 0; i < children_->size(); ++i) {
            RenderComparison childComp = (*children_)[i]->compareTo(*(*otherSpan->children_)[i]);
            if (childComp > result) result = childComp;
            if (result == RenderComparison::LAYOUT) return result;
        }
    }
    return result;
}

bool TextSpan::operator==(const InlineSpan& other) const {
    if (this == &other) return true;
    if (getType() != other.getType()) return false;
    if (!InlineSpan::operator==(other)) return false;
    const TextSpan* otherSpan = static_cast<const TextSpan*>(&other);
    bool childrenEqual = (!children_.has_value() && !otherSpan->children_.has_value()) ||
                         (children_.has_value() && otherSpan->children_.has_value() &&
                          children_->size() == otherSpan->children_->size() &&
                          std::equal(children_->begin(), children_->end(), otherSpan->children_->begin(),
                                     [](const auto& a, const auto& b) { return *a == *b; }));
    return text_ == otherSpan->text_ &&
           recognizer_ == otherSpan->recognizer_ &&
           semanticsLabel_ == otherSpan->semanticsLabel_ &&
           mouseCursor_ == otherSpan->mouseCursor_ &&
           childrenEqual;
}

std::size_t TextSpan::hashCode() const {
    std::size_t hash = InlineSpan::hashCode();
    hash ^= text_.has_value() ? std::hash<std::string>{}(*text_) : 0;
    hash ^= std::hash<std::shared_ptr<GestureRecognizer>>{}(recognizer_);
    hash ^= semanticsLabel_.has_value() ? std::hash<std::string>{}(*semanticsLabel_) : 0;
    // [TODO]
    // hash ^= mouseCursor_.hashCode();
    if (children_.has_value()) {
        for (const auto& child : *children_) {
            hash ^= child->hashCode();
        }
    }
    return hash;
}

std::string TextSpan::toStringShort() const {
    return "TextSpan";
}

void TextSpan::debugFillProperties() const {
    InlineSpan::debugFillProperties();
    // Placeholder; add debug properties when integrating diagnostics
}

// Whether or not this class inherits from HitTestTarget
bool TextSpan::isHitTestTarget() {
    return true;
}

} // namespace keels