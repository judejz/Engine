#include "image_info_cache.h"

namespace OHOS::Ace::Framework::TNFrontend {

std::map<std::string, std::shared_ptr<std::pair<float, float>>> ImageInfoCache::cache_;
std::mutex ImageInfoCache::mutex_;

void ImageInfoCache::SetCache(const std::string& url, float width, float height)
{
    std::lock_guard<std::mutex> lock(mutex_);
    cache_[url] = std::make_shared<std::pair<float, float>>(width, height);
}

std::shared_ptr<std::pair<float, float>> ImageInfoCache::GetCache(const std::string& url)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto iter = cache_.find(url);
    if (iter == cache_.end()) {
        return nullptr;
    }
    return iter->second;
}

} // namespace OHOS::Ace::Framework::TNFrontend