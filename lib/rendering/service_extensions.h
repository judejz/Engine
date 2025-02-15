#ifndef RENDERING_SERVICE_EXTENSIONS_H
#define RENDERING_SERVICE_EXTENSIONS_H
namespace keels {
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
} // namespace keels
#endif // RENDERING_SERVICE_EXTENSIONS_H