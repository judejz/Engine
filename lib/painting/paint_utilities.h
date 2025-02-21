#ifndef FLUTTER_LIB_PAINTING_PAINT_UTILITIES_H
#define FLUTTER_LIB_PAINTING_PAINT_UTILITIES_H

#include <cmath>
#include <vector>
#include <iostream>
#include <cmath>
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/ui/painting/paint.h"
#include "flutter/lib/ui/painting/path.h"

namespace keels {

    /// Draw a line between two points, which cuts diagonally back and forth across
    /// the line that connects the two points.
    ///
    /// The line will cross the line `zigs - 1` times.
    ///
    /// If `zigs` is 1, then this will draw two sides of a triangle from `start` to
    /// `end`, with the third point being `width` away from the line, as measured
    /// perpendicular to that line.
    ///
    /// If `width` is positive, the first `zig` will be to the left of the `start`
    /// point when facing the `end` point. To reverse the zigging polarity, provide
    /// a negative `width`.
    ///
    /// The line is drawn using the provided `paint` on the provided `canvas`.
    void paintZigZag(flutter::Canvas& canvas, const flutter::Paint& paint, const Offset& start, const Offset& end, int zigs, double width) {
        assert(std::isfinite(zigs) && (zigs > 0));
        
        canvas.save();
        canvas.translate(start.dx(), start.dy());

        Offset direction = end - start;
        canvas.rotate(std::atan2(direction.dy(), direction.dx()));
        const double length = direction.distance();
        const double spacing = length / (zigs * 2.0);

        auto path = flutter::CanvasPath::Create2();
        path->moveTo(0.0, 0.0);

        for (int index = 0; index < zigs; index++) {
            const double x = (index * 2.0 + 1.0) * spacing;
            const double y = width * ((index % 2) * 2.0 - 1.0);
            path->lineTo(x, y);
        }

        path->lineTo(length, 0.0);
        // FIXME error: too few arguments to function call, expected 3, have 2
        canvas.drawPath(path, paint);
        canvas.restore();
    }
}

#endif //FLUTTER_LIB_PAINTING_PAINT_UTILITIES_H
