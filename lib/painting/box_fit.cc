// box_fit.cc
#include "box_fit.h"

namespace flutter {
FittedSizes applyBoxFit(BoxFit fit, const Size& inputSize, const Size& outputSize) {
    if (inputSize.height() <= 0.0 || inputSize.width() <= 0.0 || outputSize.height() <= 0.0 || outputSize.width() <= 0.0) {
        return FittedSizes(Size(0, 0), Size(0, 0));
    }

    Size sourceSize, destinationSize;
    switch (fit) {
        case BoxFit::fill:
            sourceSize = inputSize;
            destinationSize = outputSize;
            break;
        case BoxFit::contain:
            sourceSize = inputSize;
            if (outputSize.width() / outputSize.height() > sourceSize.width() / sourceSize.height()) {
                destinationSize = Size(sourceSize.width() * outputSize.height() / sourceSize.height(), outputSize.height());
            } else {
                destinationSize = Size(outputSize.width(), sourceSize.height() * outputSize.width() / sourceSize.width());
            }
            break;
        case BoxFit::cover:
            if (outputSize.width() / outputSize.height() > inputSize.width() / inputSize.height()) {
                sourceSize = Size(inputSize.width(), inputSize.width() * outputSize.height() / outputSize.width());
            } else {
                sourceSize = Size(inputSize.height() * outputSize.width() / outputSize.height(), inputSize.height());
            }
            destinationSize = outputSize;
            break;
        case BoxFit::fitWidth:
            if (outputSize.width() / outputSize.height() > inputSize.width() / inputSize.height()) {
                // Like "cover"
                sourceSize = Size(inputSize.width(), inputSize.width() * outputSize.height() / outputSize.width());
                destinationSize = outputSize;
            } else {
                // Like "contain"
                sourceSize = inputSize;
                destinationSize = Size(outputSize.width(), sourceSize.height() * outputSize.width() / sourceSize.width());
            }
            break;
        case BoxFit::fitHeight:
            if (outputSize.width() / outputSize.height() > inputSize.width() / inputSize.height()) {
                // Like "contain"
                sourceSize = inputSize;
                destinationSize = Size(sourceSize.width() * outputSize.height() / sourceSize.height(), outputSize.height());
            } else {
                // Like "cover"
                sourceSize = Size(inputSize.height() * outputSize.width() / outputSize.height(), inputSize.height());
                destinationSize = outputSize;
            }
            break;
        case BoxFit::none:
            sourceSize = Size(std::min(inputSize.width(), outputSize.width()), std::min(inputSize.height(), outputSize.height()));
            destinationSize = sourceSize;
            break;
        case BoxFit::scaleDown:
            sourceSize = inputSize;
            destinationSize = inputSize;
            double aspectRatio = inputSize.width() / inputSize.height();
            if (destinationSize.height() > outputSize.height()) {
                destinationSize = Size(outputSize.height() * aspectRatio, outputSize.height());
            }
            if (destinationSize.width() > outputSize.width()) {
                destinationSize = Size(outputSize.width(), outputSize.width() / aspectRatio);
            }
            break;
    }
    return FittedSizes(sourceSize, destinationSize);
}
} // namespace flutter