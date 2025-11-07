#ifndef COMPONENTS_SUPPORT_H
#define COMPONENTS_SUPPORT_H


#ifdef BUBBLE_POPUP_SUPPORTED
    #define IF_BUBBLE_POPUP_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_BUBBLE_POPUP_SUPPORTED(...)
#endif

#ifdef CALENDAR_COMPONENTS_SUPPORTED
    #define IF_CALENDAR_COMPONENTS_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_CALENDAR_COMPONENTS_SUPPORTED(...)
#endif

#ifdef CANVAS_COMPONENTS_SUPPORTED
    #define IF_CANVAS_COMPONENTS_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_CANVAS_COMPONENTS_SUPPORTED(...)
#endif

#ifdef CHECKBOX_SUPPORTED
    #define IF_CHECKBOX_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_CHECKBOX_SUPPORTED(...)
#endif

#ifdef CONTAINER_MODAL_SUPPORTED
    #define IF_CONTAINER_MODAL_SUPPORTED(...) __VA_ARGS__
    #define ELSE_CONTAINER_MODAL_SUPPORTED(...)
#else
    #define IF_CONTAINER_MODAL_SUPPORTED(...)
    #define ELSE_CONTAINER_MODAL_SUPPORTED(...) __VA_ARGS__
#endif

#ifdef COUNTER_SUPPORTED
    #define IF_COUNTER_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_COUNTER_SUPPORTED(...)
#endif

#ifdef DATAPANEL_SUPPORTED
    #define IF_DATAPANEL_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_DATAPANEL_SUPPORTED(...)
#endif

#ifdef DIALOG_COMPONENTS_SUPPORTED
    #define IF_DIALOG_COMPONENTS_SUPPORTED(...) __VA_ARGS__
    #define ELSE_DIALOG_COMPONENTS_SUPPORTED(...)
#else
    #define IF_DIALOG_COMPONENTS_SUPPORTED(...)
    #define ELSE_DIALOG_COMPONENTS_SUPPORTED(...) __VA_ARGS__
#endif

#ifdef GAUGE_SUPPORTED
    #define IF_GAUGE_SUPPORTED(...) __VA_ARGS__
    #define ELSE_GAUGE_SUPPORTED(...)
#else
    #define IF_GAUGE_SUPPORTED(...)
    #define ELSE_GAUGE_SUPPORTED(...) __VA_ARGS__
#endif

#ifdef GRID_SUPPORTED
    #define IF_GRID_SUPPORTED(...) __VA_ARGS__
    #define ELSE_GRID_SUPPORTED(...)
#else
    #define IF_GRID_SUPPORTED(...)
    #define ELSE_GRID_SUPPORTED(...) __VA_ARGS__
#endif

#ifdef IMAGE_ANIMATOR_SUPPORTED
    #define IF_IMAGE_ANIMATOR_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_IMAGE_ANIMATOR_SUPPORTED(...)
#endif

#ifdef INDEXER_SUPPORTED
    #define IF_INDEXER_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_INDEXER_SUPPORTED(...)
#endif

#ifdef LINEAR_SPLIT_SUPPORTED
    #define IF_LINEAR_SPLIT_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_LINEAR_SPLIT_SUPPORTED(...)
#endif

#ifdef LOADING_PROGRESS_SUPPORTED
    #define IF_LOADING_PROGRESS_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_LOADING_PROGRESS_SUPPORTED(...)
#endif

#ifdef MARQUEE_SUPPORTED
    #define IF_MARQUEE_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_MARQUEE_SUPPORTED(...)
#endif

#ifdef NAVIGATION_SUPPORTED
    #define IF_NAVIGATION_SUPPORTED(...) __VA_ARGS__
    #define ELSE_NAVIGATION_SUPPORTED(...)
#else
    #define IF_NAVIGATION_SUPPORTED(...)
    #define ELSE_NAVIGATION_SUPPORTED(...) __VA_ARGS__
#endif

#ifdef NAVIGATOR_SUPPORTED
    #define IF_NAVIGATOR_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_NAVIGATOR_SUPPORTED(...)
#endif

#ifdef PANEL_SUPPORTED
    #define IF_PANEL_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_PANEL_SUPPORTED(...)
#endif

#ifdef PATTERNLOCK_SUPPORTED
    #define IF_PATTERNLOCK_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_PATTERNLOCK_SUPPORTED(...)
#endif

#ifdef PICKER_SUPPORTED
    #define IF_PICKER_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_PICKER_SUPPORTED(...)
#endif

#ifdef PLATFORM_VIEW_SUPPORTED
    #define IF_PLATFORM_VIEW_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_PLATFORM_VIEW_SUPPORTED(...)
#endif

#ifdef PROGRESS_COMPONENTS_SUPPORTED
    #define IF_PROGRESS_COMPONENTS_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_PROGRESS_COMPONENTS_SUPPORTED(...)
#endif

#ifdef QRCODE_SUPPORTED
    #define IF_QRCODE_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_QRCODE_SUPPORTED(...)
#endif

#ifdef RADIO_SUPPORTED
    #define IF_RADIO_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_RADIO_SUPPORTED(...)
#endif

#ifdef RATING_SUPPORTED
    #define IF_RATING_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_RATING_SUPPORTED(...)
#endif

#ifdef RELATIVE_CONTAINER_SUPPORTED
    #define IF_RELATIVE_CONTAINER_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_RELATIVE_CONTAINER_SUPPORTED(...)
#endif

#ifdef SHAPE_SUPPORTED
    #define IF_SHAPE_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_SHAPE_SUPPORTED(...)
#endif

#ifdef SIDEBAR_SUPPORTED
    #define IF_SIDEBAR_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_SIDEBAR_SUPPORTED(...)
#endif

#ifdef SLIDER_SUPPORTED
    #define IF_SLIDER_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_SLIDER_SUPPORTED(...)
#endif

#ifdef STEPPER_SUPPORTED
    #define IF_STEPPER_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_STEPPER_SUPPORTED(...)
#endif

#ifdef SVG_DOM_SUPPORTED
    #define IF_SVG_DOM_SUPPORTED(...) __VA_ARGS__
    #define ELSE_SVG_DOM_SUPPORTED(...)
#else
    #define IF_SVG_DOM_SUPPORTED(...)
    #define ELSE_SVG_DOM_SUPPORTED(...) __VA_ARGS__
#endif

#ifdef SWIPER_SUPPORTED
    #define IF_SWIPER_SUPPORTED(...) __VA_ARGS__
    #define ELSE_SWIPER_SUPPORTED(...)
#else
    #define IF_SWIPER_SUPPORTED(...)
    #define ELSE_SWIPER_SUPPORTED(...) __VA_ARGS__
#endif

#ifdef TABS_SUPPORTED
    #define IF_TABS_SUPPORTED(...) __VA_ARGS__
    #define ELSE_TABS_SUPPORTED(...)
#else
    #define IF_TABS_SUPPORTED(...)
    #define ELSE_TABS_SUPPORTED(...) __VA_ARGS__
#endif

#ifdef TEXTPICKER_SUPPORTED
    #define IF_TEXTPICKER_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_TEXTPICKER_SUPPORTED(...)
#endif

#ifdef TEXTTIMER_SUPPORTED
    #define IF_TEXTTIMER_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_TEXTTIMER_SUPPORTED(...)
#endif

#ifdef TOGGLE_SUPPORTED
    #define IF_TOGGLE_SUPPORTED(...) __VA_ARGS__
    #define ELSE_TOGGLE_SUPPORTED(...)
#else
    #define IF_TOGGLE_SUPPORTED(...)
    #define ELSE_TOGGLE_SUPPORTED(...) __VA_ARGS__
#endif

#ifdef VIDEO_SUPPORTED
    #define IF_VIDEO_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_VIDEO_SUPPORTED(...)
#endif

#ifdef WEB_SUPPORTED
    #define IF_WEB_SUPPORTED(...) __VA_ARGS__
#else
    #define IF_WEB_SUPPORTED(...)
#endif

#ifdef XCOMPONENT_SUPPORTED
    #define IF_XCOMPONENT_SUPPORTED(...) __VA_ARGS__
    #define ELSE_XCOMPONENT_SUPPORTED(...)
#else
    #define IF_XCOMPONENT_SUPPORTED(...)
    #define ELSE_XCOMPONENT_SUPPORTED(...) __VA_ARGS__
#endif

#endif