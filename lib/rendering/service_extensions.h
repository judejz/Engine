#ifndef RENDERING_SERVICE_EXTENSIONS_H
#define RENDERING_SERVICE_EXTENSIONS_H
enum class RenderingServiceExtensions : int64_t{
    invertOversizedImages,
    debugPaint,
    debugPaintBaselinesEnabled,
    repaintRainbow,
    debugDumpLayerTree,
    debugDisableClipLayers,
    debugDisablePhysicalShapeLayers,
    debugDisableOpacityLayers,
    debugDumpRenderTree,
    debugDumpSemanticsTreeInTraversalOrder,
    debugDumpSemanticsTreeInInverseHitTestOrder,
    profileRenderObjectPaints,
    profileRenderObjectLayouts,
};
#endif // RENDERING_SERVICE_EXTENSIONS_H