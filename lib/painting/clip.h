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
        virtual ~ClipContext() = default;
        virtual Canvas& getCanvas() = 0;
    
        void clipAndPaint(
            std::function<void(bool doAntiAlias)> canvasClipCall, 
            Clip clipBehavior, 
            const Rect& bounds,
            const VoidCallback& painter
        );
    
        void clipPathAndPaint(
            const Path& path, 
            Clip clipBehavior, 
            const Rect& bounds, 
            const VoidCallback& painter
        );
    
        void clipRRectAndPaint(
            const RRect& rrect, 
            Clip clipBehavior, 
            const Rect& bounds, 
            const VoidCallback& painter
        );
    
        void clipRectAndPaint(
            const Rect& rect, 
            Clip clipBehavior, 
            const Rect& bounds, 
            const VoidCallback& painter
        );
    };

}


#endif //CLIP_H
