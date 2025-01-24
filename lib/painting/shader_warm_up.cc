#include "shader_warm_up.h"
#include <iostream>


namespace keels {
SkSize ShaderWarmUp::getSize() const {
    return size;
}

std::future<void> ShaderWarmUp::execute() {
    return std::async(std::launch::async, [this]() {
        SkPictureRecorder recorder;
        SkCanvas* canvas = recorder.beginRecording(size.width(), size.height());
        warmUpOnCanvas(canvas).wait();
        sk_sp<SkPicture> picture(recorder.finishRecordingAsPicture());
        if (picture) {
            // TODO: Do something with the image
        }
    });
}
} // namespace keels