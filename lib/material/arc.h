#ifndef ARC_H
#define ARC_H

namespace keels {
    enum class CornerId {
      topLeft,
      topRight,
      bottomLeft,
      bottomRight
    };

    class Diagonal {
    public:
        constexpr Diagonal(const CornerId& beginId, const CornerId endId) :
            beginId_(beginId), endId_(endId) {};
    private:
        [[maybe_unused]] const CornerId beginId_;
        [[maybe_unused]] const CornerId endId_;
    };
}

#endif // ARC_H