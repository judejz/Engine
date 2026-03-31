#ifndef TNFRONTEND_FONTCOLLECTOR_H
#define TNFRONTEND_FONTCOLLECTOR_H

#include <string>

#include "graphic_2d_wrapper/drawing_text_declaration_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {
class FontCollector final {
public:
    FontCollector(const FontCollector&) = delete;
    FontCollector(FontCollector&&) = delete;
    FontCollector& operator=(const FontCollector&) = delete;
    FontCollector& operator=(FontCollector&&) = delete;

    static void SetFont(const std::string& fontName, const std::string& fontPath);
    static bool HasFont(const std::string& fontName);
    static Keels_Drawing_FontCollection* GetFontCollection();

private:
    FontCollector() noexcept;
    ~FontCollector();
    static FontCollector& GetInstance();

    std::unordered_map<std::string, std::string> fontMap_;
    Keels_Drawing_FontCollection* fontCollection_ = nullptr;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_FONTCOLLECTOR_H