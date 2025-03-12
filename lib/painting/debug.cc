#include "debug.h"
#include "gradient.h"


namespace keels {

ImageSizeInfo::ImageSizeInfo(const std::string& src,
                             const Size& dispSize,
                             const Size& imgSize)
    : source(src), displaySize(dispSize), imageSize(imgSize) {}

int64_t ImageSizeInfo::getDisplaySizeInBytes() const {
  return _sizeToBytes(displaySize);
}

int64_t ImageSizeInfo::getDecodedSizeInBytes() const {
  return _sizeToBytes(imageSize);
}

std::map<std::string, std::any> ImageSizeInfo::toJson() {
    std::map<std::string, std::any> result;

    result["source"] = source;

    std::map<std::string, std::any> displaySizeMap;
    displaySizeMap["width"] = displaySize.width();
    displaySizeMap["height"] = displaySize.height();
    result["displaySize"] = displaySizeMap;

    std::map<std::string, std::any> imageSizeMap;
    imageSizeMap["width"] = imageSize.width();
    imageSizeMap["height"] = imageSize.height();
    result["imageSize"] = imageSizeMap;

    // Adding remaining attributes directly.
    result["displaySizeInBytes"] = getDisplaySizeInBytes();
    result["decodedSizeInBytes"] = getDecodedSizeInBytes();

    return result;
}

bool ImageSizeInfo::operator==(const ImageSizeInfo& other) const {
  return other.source == source &&
         other.imageSize.width() == imageSize.width() &&
         other.imageSize.height() == imageSize.height() &&
         other.displaySize.width() == displaySize.width() &&
         other.displaySize.height() == displaySize.height();
}

int64_t ImageSizeInfo::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, source);
    hash_combine(seed, displaySize.hashCode());
    hash_combine(seed, imageSize.hashCode());
    return seed;
}

std::string ImageSizeInfo::toString() const {
  std::stringstream ss;
  ss << "ImageSizeInfo(" << source << ", imageSize: (" << imageSize.width()
     << ", " << imageSize.height() << "), displaySize: (" << displaySize.width()
     << ", " << displaySize.height() << "))";
  return ss.str();
}

int64_t ImageSizeInfo::_sizeToBytes(const Size& size) const {
  // Assume 4 bytes per pixel and that mipmapping will be used, which adds 4/3.
  return static_cast<int64_t>(size.width() * size.height() * 4 * (4.0 / 3.0));
}

bool debugAssertAllPaintingVarsUnset(const std::string& reason, bool debugDisableShadowsOverride) {
    // Check if any of the debug variables have been changed from their default values
    if (debugDisableShadows != debugDisableShadowsOverride || 
        // debugNetworkImageHttpClientProvider != nullptr || 
        debugOnPaintImage != nullptr || 
        debugInvertOversizedImages || 
        debugImageOverheadAllowance != _imageOverheadAllowanceDefault) {
        // TODO Throw an exception with the provided reason
        // throw std::runtime_error(reason);
    }
    return true;
}



}  // namespace keels
