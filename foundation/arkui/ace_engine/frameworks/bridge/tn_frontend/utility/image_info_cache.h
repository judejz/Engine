#ifndef TNFRONTEND_IMAGEINFOCACHE_H
#define TNFRONTEND_IMAGEINFOCACHE_H

#include <map>
#include <mutex>
#include <string>
#include <utility>

namespace OHOS::Ace::Framework::TNFrontend {
class ImageInfoCache {
public:
    static void SetCache(const std::string& url, float width, float height);
    static std::shared_ptr<std::pair<float, float>> GetCache(const std::string& url);

private:
    static std::map<std::string, std::shared_ptr<std::pair<float, float>>> cache_;
    static std::mutex mutex_;
};

} // namespace OHOS::Ace::Framework::TNFrontend
#endif // TNFRONTEND_IMAGEINFOCACHE_H
