#ifndef FLUTTER_LIB_PAINTING_CLIP_H
#define FLUTTER_LIB_PAINTING_CLIP_H


#include "paint_utilities.h"                    // class Path
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/ui/painting/paint.h"
#include "flutter/lib/base/geometry.h"          // class RRect Rect
#include "flutter/lib/animation/listenable.h"   // struct VoidCallback


namespace keels {

    enum Clip {
        None,
        HardEdge,
        AntiAlias,
        AntiAliasWithSaveLayer
    };
    
    /// Clip utilities used by [PaintingContext].
    class ClipContext {
    public:
        virtual ~ClipContext() = default;
    
        /// The canvas on which to paint.
        virtual flutter::Canvas& getCanvas() = 0;
    
        void clipAndPaint(
            std::function<void(bool doAntiAlias)> canvasClipCall,
            Clip clipBehavior,
            const Rect& bounds,
            const VoidCallback& painter
        );
    
        /// Clip [canvas] with [Path] according to [Clip] and then paint. [canvas] is
        /// restored to the pre-clip status afterwards.
        ///
        /// `bounds` is the saveLayer bounds used for [Clip.antiAliasWithSaveLayer].
        void clipPathAndPaint(
            const Path& path,
            Clip clipBehavior,
            const Rect& bounds,
            const VoidCallback& painter
        );
    
        /// Clip [canvas] with [Path] according to `rrect` and then paint. [canvas] is
        /// restored to the pre-clip status afterwards.
        ///
        /// `bounds` is the saveLayer bounds used for [Clip.antiAliasWithSaveLayer].
        void clipRRectAndPaint(
            const RRect& rrect,
            Clip clipBehavior,
            const Rect& bounds,
            const VoidCallback& painter
        );
    
        /// Clip [canvas] with [Path] according to `rect` and then paint. [canvas] is
        /// restored to the pre-clip status afterwards.
        ///
        /// `bounds` is the saveLayer bounds used for [Clip.antiAliasWithSaveLayer].
        void clipRectAndPaint(
            const Rect& rect,
            Clip clipBehavior,
            const Rect& bounds,
            const VoidCallback& painter
        );
    };
    
    }  // namespace keels

#endif //FLUTTER_LIB_PAINTING_CLIP_H
