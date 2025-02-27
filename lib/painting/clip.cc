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
        const RRect& rrect, 
        Clip clipBehavior, 
        const Rect& bounds, 
        const VoidCallback& painter
    ) {
        clipAndPaint([&](bool doAntiAlias) {
            getCanvas().clipRRect(rrect, doAntiAlias);
        }, clipBehavior, bounds, painter);
    }
    
    void ClipContext::clipRectAndPaint(
        const Rect& rect, 
        Clip clipBehavior, 
        const Rect& bounds, 
        const VoidCallback& painter
    ) {
        clipAndPaint([&](bool doAntiAlias) {
            getCanvas().clipRect(rect, doAntiAlias);
        }, clipBehavior, bounds, painter);
    }
}