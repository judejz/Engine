#ifndef NETWORK_IMAGE_IO_H
#define NETWORK_IMAGE_IO_H

#include <cassert>
#include <future>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "imageProvider.h"
#include "image_stream.h"
#include "flutter/lib/base/future.h"

namespace keels {
using _SimpleDecoderCallback =
    std::function<std::future<std::shared_ptr<Codec>>(
        std::shared_ptr<ImmutableBuffer>)>;

class NetworkImage : std::enable_shared_from_this<NetworkImage>,
                     public ImageProvider,
                     public ImageProviderNetworkImage {
 public:
  NetworkImage(
      const std::string& url,
      double scale = 1.0,
      std::optional<std::map<std::string, std::string>> headers = std::nullopt);

 public:
  const std::string url;
  const double scale;
  std::optional<std::map<std::string, std::string>> headers;

  // override
  Future<std::shared_ptr<NetworkImage>> obtainKey(
      const ImageConfiguration& configuration);

  // override
  std::shared_ptr<ImageStreamCompleter> loadBuffer(
      const ImageProviderNetworkImage& key,
      const DecoderBufferCallback& decode);

  // TODO override 返回类型不一致，无法override,暂时命名 loadImage2
  std::shared_ptr<ImageStreamCompleter> loadImage2(
      const ImageProviderNetworkImage& key,
      const ImageProviderImageDecoderCallback& decode);

  Future<std::shared_ptr<Codec>> _loadAsync(
    std::shared_ptr<NetworkImage> key,
    std::function<void(std::shared_ptr<ImageChunkEvent>)>
          chunkEvents,
      _SimpleDecoderCallback decode);

  // override
  bool operator==(const NetworkImage& other) const;

  // override
  size_t getHashCode() const;

  // override
  std::string toString() const;

 private:
  // TODO http相关，暂不改
  // static std::shared_ptr<HttpClient> _sharedHttpClient;
  // static std::shared_ptr<HttpClient> _httpClient();
};

}  // namespace keels
#endif  // NETWORK_IMAGE_IO_H