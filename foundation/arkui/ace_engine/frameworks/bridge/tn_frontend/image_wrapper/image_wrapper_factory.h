#ifndef TNFRONTEND_IMAGEWRAPPER_IMAGEWRAPPERFACTORY_H
#define TNFRONTEND_IMAGEWRAPPER_IMAGEWRAPPERFACTORY_H

#include <memory>

#include "image_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {
class ImageWrapperFactory {
public:
    static std::shared_ptr<ImageWrapper> CreateImageWrapper();
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_IMAGEWRAPPER_IMAGEWRAPPERFACTORY_H
