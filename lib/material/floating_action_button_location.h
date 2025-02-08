#ifndef FLOATING_ACTION_BUTTON_LOCATION_H
#define FLOATING_ACTION_BUTTON_LOCATION_H

namespace keels {
    // abstract
    class FloatingActionButtonLocation {
    public:
        FloatingActionButtonLocation() = default;
        virtual ~FloatingActionButtonLocation() = 0;
    };

    // abstract
    class StandardFabLocation : public FloatingActionButtonLocation {
    public:
        StandardFabLocation() = default;
    };

    // with FabStartOffsetX, FabTopOffsetY
    class StartTopFabLocation : public StandardFabLocation {
    public:
        StartTopFabLocation() = default;
    };

    // with FabMiniOffsetAdjustment, FabStartOffsetX, FabTopOffsetY
    class MiniStartTopFabLocation : public StandardFabLocation {
    public:
        MiniStartTopFabLocation() = default;
    };

    // with FabCenterOffsetX, FabTopOffsetY
    class CenterTopFabLocation : public StandardFabLocation {
    public:
        CenterTopFabLocation() = default;
    };

    // with FabMiniOffsetAdjustment, FabCenterOffsetX, FabTopOffsetY
    class MiniCenterTopFabLocation : public StandardFabLocation {
    public:
        MiniCenterTopFabLocation() = default;
    };

    // with FabEndOffsetX, FabTopOffsetY
    class EndTopFabLocation : public StandardFabLocation {
    public:
        EndTopFabLocation() = default;
    };

    // with FabMiniOffsetAdjustment, FabEndOffsetX, FabTopOffsetY
    class MiniEndTopFabLocation : public StandardFabLocation {
    public:
        MiniEndTopFabLocation() = default;
    };

    // with FabStartOffsetX, FabFloatOffsetY
    class StartFloatFabLocation : public StandardFabLocation {
    public:
        StartFloatFabLocation() = default;
    };

    // with FabMiniOffsetAdjustment, FabStartOffsetX, FabFloatOffsetY
    class MiniStartFloatFabLocation : public StandardFabLocation {
    public:
        MiniStartFloatFabLocation() = default;
    };

    // with FabCenterOffsetX, FabFloatOffsetY
    class CenterFloatFabLocation : public StandardFabLocation {
    public:
        CenterFloatFabLocation() = default;
    };

    // with FabMiniOffsetAdjustment, FabCenterOffsetX, FabFloatOffsetY
    class MiniCenterFloatFabLocation : public StandardFabLocation {
    public:
        MiniCenterFloatFabLocation() = default;
    };

    // with FabEndOffsetX, FabFloatOffsetY
    class EndFloatFabLocation : public StandardFabLocation {
    public:
        EndFloatFabLocation() = default;
    };

    // with FabMiniOffsetAdjustment, FabEndOffsetX, FabFloatOffsetY
    class MiniEndFloatFabLocation : public StandardFabLocation {
    public:
        MiniEndFloatFabLocation() = default;
    };

    // with FabStartOffsetX, FabDockedOffsetY
    class StartDockedFabLocation : public StandardFabLocation {
    public:
        StartDockedFabLocation() = default;
    };

    // with FabMiniOffsetAdjustment, FabStartOffsetX, FabDockedOffsetY
    class MiniStartDockedFabLocation : public StandardFabLocation {
    public:
        MiniStartDockedFabLocation() = default;
    };

    // with FabCenterOffsetX, FabDockedOffsetY
    class CenterDockedFabLocation : public StandardFabLocation {
    public:
        CenterDockedFabLocation() = default;
    };

    // with FabMiniOffsetAdjustment, FabCenterOffsetX, FabDockedOffsetY
    class MiniCenterDockedFabLocation : public StandardFabLocation {
    public:
        MiniCenterDockedFabLocation() = default;
    };

    // with FabEndOffsetX, FabDockedOffsetY
    class EndDockedFabLocation : public StandardFabLocation {
    public:
        EndDockedFabLocation() = default;
    };

    // with FabMiniOffsetAdjustment, FabEndOffsetX, FabDockedOffsetY
    class MiniEndDockedFabLocation : public StandardFabLocation {
    public:
        MiniEndDockedFabLocation() = default;
    };

    // with FabEndOffsetX, FabContainedOffsetY
    class EndContainedFabLocation : public StandardFabLocation {
    public:
        EndContainedFabLocation() = default;
    };

    // abstract
    class FloatingActionButtonAnimator {
    public:
        FloatingActionButtonAnimator() = default;
        virtual ~FloatingActionButtonAnimator() = 0;
    };

    class ScalingFabMotionAnimator : public FloatingActionButtonAnimator {
    public:
        ScalingFabMotionAnimator() = default;
    };

}

#endif // FLOATING_ACTION_BUTTON_LOCATION_H