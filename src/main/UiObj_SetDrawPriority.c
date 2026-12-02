#include "ui_object.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
} UiDrawPriorityTransitionSlotView;



typedef struct { u32 a, b, c; } V3;

void UiObj_SetDrawPriority(UiObj *object, s16 drawPriority)
{
    if (object == 0) {
        return;
    }
    object->drawPriority = drawPriority;
    if (object->parent == 0) {
        object->registryOrderDirty = 1;
    } else {
        object->parent->childOrderDirty = 1;
    }
}
