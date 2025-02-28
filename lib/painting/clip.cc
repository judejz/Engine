#include "clip.h"

namespace keels {
    void ClipContext::clipAndPaint(
        std::function<void(bool doAntiAlias)> canvasClipCall, 
        Clip clipBehavior, 
        const Rect& bounds, 
        const VoidCallback& painter
    ) {
        getCanvas().save();
        switch (clipBehavior) {
            case Clip::NONE:
                break;
            case Clip::HARD_EDGE:
                canvasClipCall(false);
                break;
            case Clip::ANTI_ALIAS:
                canvasClipCall(true);
                break;
            case Clip::ANTI_ALIAS_WITH_SAVE_LAYER: {
                canvasClipCall(true);
                ::keels::Paint paint;
                getCanvas().saveLayer2(bounds, paint);
                break;
            }
        }
        painter();
        if (clipBehavior == Clip::ANTI_ALIAS_WITH_SAVE_LAYER) {
            getCanvas().restore();
        }
        getCanvas().restore();
    }
    
    void ClipContext::clipPathAndPaint(
        fml::RefPtr<Path>& path, 
        Clip clipBehavior, 
        const Rect& bounds, 
        const VoidCallback& painter
    ) {
        clipAndPaint([&](bool doAntiAlias) {
            getCanvas().clipPath(path.get(), doAntiAlias);
        }, clipBehavior, bounds, painter);
    }
    
    void ClipContext::clipRRectAndPaint(
        const ::keels::RRect& rrect, 
        Clip clipBehavior, 
        const Rect& bounds, 
        const VoidCallback& painter
    ) {
        clipAndPaint([&](bool doAntiAlias) {
            getCanvas().clipRRect2(rrect, doAntiAlias);
        }, clipBehavior, bounds, painter);
    }
    
    void ClipContext::clipRectAndPaint(
        const Rect& rect, 
        Clip clipBehavior, 
        const Rect& bounds, 
        const VoidCallback& painter
    ) {
        // [TODO] Canvas
        // clipAndPaint([&](bool doAntiAlias) {
        //     getCanvas().clipRect2(rect,DlCanvas::ClipOp::k doAntiAlias);
        // }, clipBehavior, bounds, painter);
    }
}