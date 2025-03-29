#ifndef NOTCHED_SHAPES_H
#define NOTCHED_SHAPES_H

#include "basic_types.h"
#include "borders.h"
namespace keels {
    class NotchedShape {
        public:
            NotchedShape() = default;
            virtual ~NotchedShape() = default;
            
            virtual fml::RefPtr<Path> getOuterPath(const Rect& host, 
                                                 const std::optional<Rect>& guest) const = 0;
        };
        
        class CircularNotchedRectangle : public NotchedShape {
        public:
            CircularNotchedRectangle() = default;
            
            fml::RefPtr<Path> getOuterPath(const Rect& host, 
                                         const std::optional<Rect>& guest) const override;
        };
        
        class AutomaticNotchedShape : public NotchedShape {
        public:
            AutomaticNotchedShape(std::shared_ptr<ShapeBorder> host_shape,
                                 std::shared_ptr<ShapeBorder> guest_shape = nullptr);
            
            fml::RefPtr<Path> getOuterPath(const Rect& host_rect,
                                         const std::optional<Rect>& guest_rect) const override;
        
        private:
            std::shared_ptr<ShapeBorder> host_;
            std::shared_ptr<ShapeBorder> guest_;
        };
} // namespace keels
#endif // NOTCHED_SHAPES_H
