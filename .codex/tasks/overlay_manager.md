refactor code in following files:
foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/overlay/overlay_manager.cpp
foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/overlay/overlay_manager.h
foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/overlay/sheet_presentation_pattern.h
foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/overlay/sheet_presentation_pattern.cpp
foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/overlay/modal_presentation_pattern.h
foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/overlay/modal_presentation_pattern.cpp
foundation/arkui/ace_engine/frameworks/core/components_ng/pattern/pattern.h

to make OverlayManager do not rely on SheetPresentationPattern or ModalPresentationPattern directly
make sure any code logic should not be changed, espacially logic branchs must keep exactly same with it is before refactor
