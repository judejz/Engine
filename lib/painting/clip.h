#ifndef CLIP_H
#define CLIP_H


#include "../ui/painting/canvas.h"  // class Canvas
#include "../ui/painting/paint.h"   // class Paint
#include "paint_utilities.h"        // class Path
#include "../base/geometry.h"       // class RRect Rect
#include "../animation/listenable.h"   // struct VoidCallback

namespace keels {

    enum Clip {
        none,
        hardEdge,
        antiAlias,
        antiAliasWithSaveLayer
    };

    class ClipContext {
    public:
        virtual Canvas& getCanvas() = 0;
        virtual ~ClipContext() = default;


        void clipAndPaint(std::function<void(bool doAntiAlias)> canvasClipCall, Clip clipBehavior, const Rect& bounds, const VoidCallback& painter) {
            getCanvas().save();
            switch (clipBehavior) {
                case Clip::none:
                    break;
                case Clip::hardEdge:
                    canvasClipCall(false);
                    break;
                case Clip::antiAlias:
                    canvasClipCall(true);
                    break;
                case Clip::antiAliasWithSaveLayer:
                    canvasClipCall(true);
                    getCanvas().saveLayer(bounds, Paint());
                    break;
            }
            painter();
            if (clipBehavior == Clip::antiAliasWithSaveLayer) {
                getCanvas().restore();
            }
            getCanvas().restore();
        }
    };


}


#endif //CLIP_H
