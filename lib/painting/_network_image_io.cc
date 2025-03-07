#include "_network_image_io.h"
#include <future>
#include <iostream>  // For debug output
#include <sstream>
#include "flutter/lib/foundation/synchronous_future.h"
#include "gradient.h"


namespace keels {

NetworkImage::NetworkImage(
    const std::string& url,
    double scale,
    std::optional<std::map<std::string, std::string>> headers)
    : url(url), scale(scale), headers(headers) {}

Future<std::shared_ptr<NetworkImage>> NetworkImage::obtainKey(
    const ImageConfiguration& configuration) {
  return SynchronousFuture<std::shared_ptr<NetworkImage>>(shared_from_this());
}

std::shared_ptr<ImageStreamCompleter> NetworkImage::loadBuffer(
    const ImageProviderNetworkImage& key,
    const DecoderBufferCallback& decode) {
  // TODO
  return std::shared_ptr<MultiFrameImageStreamCompleter>();
}

std::shared_ptr<ImageStreamCompleter> NetworkImage::loadImage2(
    const ImageProviderNetworkImage& key,
    const ImageProviderImageDecoderCallback& decode) {
  // TODO
  return std::shared_ptr<MultiFrameImageStreamCompleter>();
}

// Future<std::shared_ptr<Codec>> NetworkImage::_loadAsync(
//   std::shared_ptr<NetworkImage> key,
//   std::function<void(std::shared_ptr<ImageChunkEvent>)>
//       chunkEvents,
//   _SimpleDecoderCallback decode){
//   return nullptr;
// }

bool NetworkImage::operator==(const NetworkImage& other) const {
  if (other.url != url || other.scale != scale) {
    return false;
  }
  return true;
}

size_t NetworkImage::getHashCode() const {
  size_t seed = 0;
  hash_combine(seed, url);
  hash_combine(seed, scale);
  return seed;
}

std::string NetworkImage::toString() const {
  std::ostringstream oss;
  oss << "NetworkImage(\"" << url << "\", scale: " << scale << ")";
  return oss.str();
}

}  // namespace keels
