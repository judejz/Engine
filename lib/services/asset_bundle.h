#ifndef FLUTTER_LIB_SERVICES_ASSET_BUNDLE_H
#define FLUTTER_LIB_SERVICES_ASSET_BUNDLE_H

#include <future>
#include <string>
#include <vector>
#include <functional>
#include <iostream>
#include <memory>

namespace keels {
class AssetBundle {
public:
    virtual ~AssetBundle() = default;
    virtual std::future<std::vector<uint8_t>> load(const std::string& key) = 0;
};
} // namespace keels

#endif // FLUTTER_LIB_SERVICES_ASSET_BUNDLE_H