#include "font_collector.h"

#include "graphic_2d_wrapper/drawing_font_collection_wrapper.h"
#include "graphic_2d_wrapper/drawing_register_font_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {
FontCollector::FontCollector() noexcept
{
    fontCollection_ = Keels_Drawing_CreateSharedFontCollection();
}

FontCollector::~FontCollector()
{
    if (fontCollection_ == nullptr) {
        return;
    }
    Keels_Drawing_DestroyFontCollection(fontCollection_);
    fontCollection_ = nullptr;
}

FontCollector& FontCollector::GetInstance()
{
    static FontCollector collector;
    return collector;
}

void FontCollector::SetFont(const std::string& fontName, const std::string& fontPath)
{
    auto errCode = Keels_Drawing_RegisterFont(GetFontCollection(), fontName.c_str(), fontPath.c_str());
    if (errCode != 0) {
        // [TODO] log error
        return;
    }
    GetInstance().fontMap_[fontName] = fontPath;
}

bool FontCollector::HasFont(const std::string& fontName)
{
    return GetInstance().fontMap_.find(fontName) != GetInstance().fontMap_.end();
}

Keels_Drawing_FontCollection* FontCollector::GetFontCollection()
{
    return GetInstance().fontCollection_;
}
} // namespace OHOS::Ace::Framework::TNFrontend
