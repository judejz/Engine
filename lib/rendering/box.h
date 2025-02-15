#ifndef RENDERING_BOX_H
#define RENDERING_BOX_H
namespace keels {
class BoxConstraints {
    double getMinWidth() {
        return minWidth;
    }
    double minWidth = 0.0;
};
} // namespace keels
#endif // RENDERING_BOX_H