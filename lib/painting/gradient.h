#ifndef GRADIENT_H
#define GRADIENT_H

#include <vector>
#include <cmath>
#include <numbers>
#include "alignment.h"
#include "matrix4.h"
#include "flutter/lib/ui/painting/shader.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/base/geometry.h"

#define PI 3.14159265358979323846

namespace keels {
    enum class TileMode {
        clamp,
        repeated,
        mirror,
        decal,
    };
      
    
    class ColorsAndStops {
    public:
        ColorsAndStops(
            const std::vector<Color>& colors, 
            const std::vector<double>& stops
        ) : colors(colors), stops(stops) {}
    
        const std::vector<Color> colors;
        const std::vector<double> stops;
    };

    class GradientTransform {
    public:
        GradientTransform() = default;
        virtual ~GradientTransform() = default;
    
        virtual std::optional<Matrix4> transform(
            const Rect& bounds,
            std::optional<TextDirection> textDirection
        ) const = 0;

        virtual std::string toString() const{
            return "GradientTransform";
        };

    
    protected:
        GradientTransform(const GradientTransform&) = delete;
        GradientTransform& operator=(const GradientTransform&) = delete;
    };


    class GradientRotation : public GradientTransform {
    public:
        explicit GradientRotation(double radians);
    
        double getRadians() const { return radians_; }
    
        std::optional<Matrix4> transform (
            const Rect& bounds,
            std::optional<TextDirection> textDirection
        ) const override;
    
        bool operator==(const GradientRotation& other) const;
    
        bool operator!=(const GradientRotation& other) const { return !(*this == other); }
    
        size_t hashCode() const;
    
        std::string toString() const override;
    
    private:
        const double radians_;
    };

    enum class GradientType {
        LinearGradientType,
        RadialGradientType,
        SweepGradientType
    };

    class Gradient {
    public:
        std::vector<Color> colors;
        std::optional<std::vector<double>> stops;
        std::shared_ptr<GradientTransform> transform;

        Gradient(
            const std::vector<Color>& colors, 
            const std::optional<std::vector<double>> stops = std::nullopt, 
            const std::shared_ptr<GradientTransform> transform = nullptr);
        
        virtual ~Gradient() = default;

        virtual std::unique_ptr<flutter::Shader> createShader(const Rect& rect, std::optional<TextDirection> textDirection) = 0;

        virtual std::unique_ptr<Gradient> scale(double factor) = 0;

        virtual GradientType getType() const = 0;
        virtual std::unique_ptr<Gradient> lerpFrom(Gradient* a, double t);

        virtual std::unique_ptr<Gradient> lerpTo(Gradient* b, double t);

        static std::unique_ptr<Gradient> lerp(Gradient* a, Gradient* b, double t);

        std::vector<double> impliedStops() const;

    private:
        std::optional<std::array<std::array<double, 4>, 4>> ResolveTransform(const Rect& bounds, 
            std::optional<TextDirection> textDirection) const;
    };

    
    class LinearGradient : public Gradient {
    public:
        
        std::shared_ptr<AlignmentGeometry> begin;
        std::shared_ptr<AlignmentGeometry> end;
        TileMode tileMode;

        LinearGradient(
            std::shared_ptr<AlignmentGeometry> begin = std::make_shared<Alignment>(Alignment::centerLeft),
            std::shared_ptr<AlignmentGeometry> end = std::make_shared<Alignment>(Alignment::centerRight),
            std::vector<Color> colors = {},
            std::optional<std::vector<double>> stops = std::nullopt,
            TileMode tileMode = TileMode::clamp,
            std::shared_ptr<GradientTransform> transform = nullptr
        );

        std::unique_ptr<flutter::Shader> createShader(const Rect& rect, std::optional<TextDirection> textDirection) override;

        std::unique_ptr<Gradient> scale(double factor) override;
    
        GradientType getType() const override;
        std::unique_ptr<Gradient> lerpFrom(Gradient* a, double t) override;
        std::unique_ptr<Gradient> lerpTo(Gradient* b, double t) override;
    
        
        static std::unique_ptr<LinearGradient> lerp(
            Gradient* a,
            Gradient* b,
            double t
        );
    
        bool operator==(const LinearGradient& other) const;
    
        size_t hashCode() const;
    
        std::string toString() const;

    };
    
    class RadialGradient : public Gradient {
    public:
        std::shared_ptr<AlignmentGeometry> center;
        double radius;
        TileMode tileMode;
        std::shared_ptr<AlignmentGeometry> focal;
        double focalRadius;

        // Constructor
        RadialGradient(
            std::shared_ptr<AlignmentGeometry> center = std::make_shared<Alignment>(Alignment::center),
            double radius = 0.5,
            std::vector<Color> colors = {},
            std::optional<std::vector<double>> stops = std::nullopt,
            TileMode tileMode = TileMode::clamp,
            std::shared_ptr<AlignmentGeometry> focal = nullptr,
            double focalRadius = 0.0,
            std::shared_ptr<GradientTransform> transform = nullptr
        );

        std::unique_ptr<flutter::Shader> createShader(const Rect& rect, std::optional<TextDirection> textDirection) override;
        std::unique_ptr<Gradient> scale(double factor) override;
        GradientType getType() const override;

        std::unique_ptr<Gradient> lerpFrom(Gradient* a, double t) override;
        std::unique_ptr<Gradient> lerpTo(Gradient* b, double t) override;
        static std::unique_ptr<RadialGradient> lerp( Gradient* a, Gradient* b, double t);
    
        bool operator==(const RadialGradient& other) const;
        size_t hashCode() const;
        std::string toString() const;
    };

    class SweepGradient : public Gradient {
    public:
        std::shared_ptr<AlignmentGeometry> center;
        double startAngle;
        double endAngle;
        TileMode tileMode;

        // Constructor
        SweepGradient(
            std::shared_ptr<AlignmentGeometry> center = std::make_shared<Alignment>(Alignment::center),
            double startAngle = 0.0,
            double endAngle = PI * 2,
            std::vector<Color> colors = {},
            std::optional<std::vector<double>> stops = std::nullopt,
            TileMode tileMode = TileMode::clamp,
            std::shared_ptr<GradientTransform> transform = nullptr
        );

        std::unique_ptr<flutter::Shader> createShader(const Rect& rect, std::optional<TextDirection> textDirection) override;
        std::unique_ptr<Gradient> scale(double factor) override;
        GradientType getType() const override;

        std::unique_ptr<Gradient> lerpFrom(Gradient* a, double t) override;
        std::unique_ptr<Gradient> lerpTo(Gradient* b, double t) override;
        static std::unique_ptr<SweepGradient> lerp( Gradient* a, Gradient* b, double t);
    
        bool operator==(const SweepGradient& other) const;
        size_t hashCode() const;
        std::string toString() const;
    };

}


#endif //GRADIENT_H
