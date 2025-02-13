#ifndef PAINT_UTILITIES_H
#define PAINT_UTILITIES_H

#include <cmath>
#include <vector>
#include <iostream>
#include <cmath>

#include "../gestures/offset.h"
#include "../ui/painting/canvas.h"
#include "../ui/painting/paint.h"
#include "../ui/painting/path.h"

namespace keels {

    class Path{

    };

    void paintZigZag(flutter::Canvas& canvas, const flutter::Paint& paint, const Offset& start, const Offset& end, int zigs, double width) {
        // TODO dart中是assert，后续适配
        if (zigs <= 0 || !std::isfinite(zigs)) {
            return;
        }

        canvas.save();
        canvas.translate(start.dx, start.dy);

        Offset direction = end - start;
        canvas.rotate(std::atan2(direction.dy, direction.dx));
        const double length = direction.distance();
        const double spacing = length / (zigs * 2.0);

        auto path = flutter::CanvasPath::Create2()
        path->moveTo(100.0, 200.0);

        for (int index = 0; index < zigs; index++) {
            const double x = (index * 2.0 + 1.0) * spacing;
            const double y = width * ((index % 2) * 2.0 - 1.0);
            path.lineTo(x, y);
        }

        path.lineTo(length, 0.0);
        canvas.drawPath(path, paint);
        canvas.restore();
    }
}

#endif //PAINT_UTILITIES_H
