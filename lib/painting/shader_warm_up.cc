#include "shader_warm_up.h"
#include <iostream>

SkSize ShaderWarmUp::getSize() const {
    return size;
}

std::future<void> ShaderWarmUp::execute() {
    return std::async(std::launch::async, [this]() {
        SkPictureRecorder recorder;
        SkCanvas* canvas = recorder.beginRecording(size.width(), size.height());
        warmUpOnCanvas(canvas).wait();
        std::unique_ptr<SkPicture> picture(recorder.finishRecordingAsPicture());
        if (picture) {
            SkImageInfo imageInfo = SkImageInfo::MakeN32Premul(size.width(), size.height());
            std::unique_ptr<SkImage> image(picture->makeImageSnapshot());
            if (image) {
                // Do something with the image if needed
                std::cout << "Shader warm-up completed." << std::endl;
            }
        }
    });
}