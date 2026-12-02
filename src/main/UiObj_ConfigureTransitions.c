#include "ui_object.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
} UiObjectVisibilityTransitionSlot;



typedef struct { u32 a, b, c; } V3;

extern void UiObj_ConfigureTransitionSlot(UiObj *object, s32 slotIndex, void *descriptor);

void UiObj_ConfigureTransitions(UiObj *object, u8 *descriptors)
{
    if (object == 0) {
        return;
    }
    if (descriptors != 0) {
        UiObj_ConfigureTransitionSlot(object, 0, descriptors);
        UiObj_ConfigureTransitionSlot(object, 1, descriptors + 8);
    } else {
        UiObj_ConfigureTransitionSlot(object, 0, 0);
        UiObj_ConfigureTransitionSlot(object, 1, 0);
    }
}
