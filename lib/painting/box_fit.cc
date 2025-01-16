#include "box_fit.h"

namespace keels {
FittedSizes applyBoxFit(BoxFit fit, const flutter::Size& inputSize, const flutter::Size& outputSize) {
    if (inputSize.height() <= 0.0 || inputSize.width() <= 0.0 || outputSize.height() <= 0.0 || outputSize.width() <= 0.0) {
        return FittedSizes(flutter::Size(0, 0), flutter::Size(0, 0));
    }

    flutter::Size sourceSize, destinationSize;
    switch (fit) {
        case BoxFit::fill:
            sourceSize = inputSize;
            destinationSize = outputSize;
            break;
        case BoxFit::contain:
            sourceSize = inputSize;
            if (outputSize.width() / outputSize.height() > sourceSize.width() / sourceSize.height()) {
                destinationSize = flutter::Size(sourceSize.width() * outputSize.height() / sourceSize.height(), outputSize.height());
            } else {
                destinationSize = flutter::Size(outputSize.width(), sourceSize.height() * outputSize.width() / sourceSize.width());
            }
            break;
        case BoxFit::cover:
            if (outputSize.width() / outputSize.height() > inputSize.width() / inputSize.height()) {
                sourceSize = flutter::Size(inputSize.width(), inputSize.width() * outputSize.height() / outputSize.width());
            } else {
                sourceSize = flutter::Size(inputSize.height() * outputSize.width() / outputSize.height(), inputSize.height());
            }
            destinationSize = outputSize;
            break;
        case BoxFit::fitWidth:
            if (outputSize.width() / outputSize.height() > inputSize.width() / inputSize.height()) {
                // Like "cover"
                sourceSize = flutter::Size(inputSize.width(), inputSize.width() * outputSize.height() / outputSize.width());
                destinationSize = outputSize;
            } else {
                // Like "contain"
                sourceSize = inputSize;
                destinationSize = flutter::Size(outputSize.width(), sourceSize.height() * outputSize.width() / sourceSize.width());
            }
            break;
        case BoxFit::fitHeight:
            if (outputSize.width() / outputSize.height() > inputSize.width() / inputSize.height()) {
                // Like "contain"
                sourceSize = inputSize;
                destinationSize = flutter::Size(sourceSize.width() * outputSize.height() / sourceSize.height(), outputSize.height());
            } else {
                // Like "cover"
                sourceSize = flutter::Size(inputSize.height() * outputSize.width() / outputSize.height(), inputSize.height());
                destinationSize = outputSize;
            }
            break;
        case BoxFit::none:
            sourceSize = flutter::Size(std::min(inputSize.width(), outputSize.width()), std::min(inputSize.height(), outputSize.height()));
            destinationSize = sourceSize;
            break;
        case BoxFit::scaleDown:
            sourceSize = inputSize;
            destinationSize = inputSize;
            double aspectRatio = inputSize.width() / inputSize.height();
            if (destinationSize.height() > outputSize.height()) {
                destinationSize = flutter::Size(outputSize.height() * aspectRatio, outputSize.height());
            }
            if (destinationSize.width() > outputSize.width()) {
                destinationSize = flutter::Size(outputSize.width(), outputSize.width() / aspectRatio);
            }
            break;
    }
    return FittedSizes(sourceSize, destinationSize);
}
} // namespace keels