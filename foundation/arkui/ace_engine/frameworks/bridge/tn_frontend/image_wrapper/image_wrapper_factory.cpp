#include "image_wrapper_factory.h"

#include "default_image_wrapper.h"

#ifdef USE_CUSTOM_IMAGE
#include "custom_image_wrapper.h"
#endif

namespace OHOS::Ace::Framework::TNFrontend {

std::shared_ptr<ImageWrapper> ImageWrapperFactory::CreateImageWrapper()
{
#ifdef USE_CUSTOM_IMAGE
    return std::make_shared<CustomImageWrapper>();
#else
    return std::make_shared<DefaultImageWrapper>();
#endif
}
} // namespace OHOS::Ace::Framework::TNFrontend
