#ifndef FLUTTER_LIB_FOUNDATION_NODE_H_
#define FLUTTER_LIB_FOUNDATION_NODE_H_

#include <any>
#include <optional>
#include <cassert>

namespace keels {
    // DEPRECATED
    template <typename T>
    class AbstractNode {
    public:
        int64_t getDepth() {
            return depth_;
        }

        void setDepth(int64_t depth) {
            depth_ = depth;
        }

        std::optional<T> getOwner() {
            return owner_;
        }

        bool getAttached() {
            return owner_.has_value();
        }

        std::optional<std::shared_ptr<AbstractNode>> getParent() {
            return parent_;
        }

        void setParent(std::shared_ptr<AbstractNode> parent) {
            parent_ = parent;
        }

        void redepthChild(std::shared_ptr<AbstractNode> child) {
            assert(child->getOwner().has_value() && getOwner().has_value() && &(child->getOwner().value()) == &(getOwner().value()));
            if (child->getDepth() <= getDepth()) {
                child->setDepth(getDepth() + 1);
                child->redepthChildren();
            }
        }

        void redepthChildren() {}

        void attach(T& owner) {
            assert(!owner_.has_value());
            owner_ = std::make_optional(owner);
        }

        void detach() {
            assert(owner_.has_value());
            owner_ = std::nullopt;
            assert(!getParent().has_value() || getAttached() == getParent().value() -> getAttached());
        }

        void adoptChild(std::shared_ptr<AbstractNode> child) {
            assert(!child->getParent().has_value());
            assert([&](){
                std::shared_ptr<AbstractNode> node = std::shared_ptr<AbstractNode>(this);
                while (node -> getParent().has_value()) {
                    node = node -> getParent().value();
                }
                assert(node != child);
                return true;
            }());
            child->setParent(std::shared_ptr<AbstractNode>(this));
            if (getAttached()) {
                child -> attach(owner_);
            }
            redepthChild(child);
        }

        void dropChild(std::shared_ptr<AbstractNode> child) {
            assert(child->getParent() == std::shared_ptr<AbstractNode>(this));
            assert(child->getAttached() == getAttached());
            child ->setParent(nullptr);
            if (getAttached()) {
                child->detach();
            }
        }

        virtual ~AbstractNode() = default;

    private:
        int64_t depth_;

        // FIXME T change to base class
        std::optional<T> owner_;

        std::optional<std::shared_ptr<AbstractNode>> parent_;
    };
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_NODE_H_