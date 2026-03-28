#include "image_wrapper.h"

#include "default_image_wrapper.h"

#ifdef USE_JD_IMAGE
#include "jd_image_wrapper.h"
#endif

namespace OHOS::Ace::Framework::TNFrontend {

std::shared_ptr<ImageWrapper> ImageWrapperFactory::CreateImageWrapper() {
#ifdef USE_JD_IMAGE
    return std::make_shared<JDImageWrapper>();
#else
    return std::make_shared<DefaultImageWrapper>();
#endif
}
} // namespace OHOS::Ace::Framework::TNFrontend
