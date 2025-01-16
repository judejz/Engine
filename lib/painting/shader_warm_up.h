#ifndef SHADER_WARM_UP_H
#define SHADER_WARM_UP_H

#include <future>
#include <memory>
#include <functional>
#include <utility>

#include "include/core/SkCanvas.h"
#include "include/core/SkPicture.h"
#include "include/core/SkImage.h"
#include "include/core/SkSize.h"

class ShaderWarmUp {
public:
    virtual ~ShaderWarmUp() = default;

    virtual SkSize getSize() const;
    virtual std::future<void> warmUpOnCanvas(SkCanvas* canvas) = 0;
    std::future<void> execute();

protected:
    SkSize size = SkSize::Make(100.0f, 100.0f);
};

#endif // SHADER_WARM_UP_H