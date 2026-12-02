#include "ui_object.h"



typedef struct { u32 a, b, c; } V3;

typedef struct {
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
    u8 opacityScalingEnabled;
} UiTransitionDescriptorAccess;

void UiObj_ConfigureTransitionSlot(UiObj *object, u32 slotIndex, UiTransitionDescriptorAccess *descriptor)
{
    UiTransitionSlot *slot;

    if (object == 0) {
        return;
    }
    if (slotIndex >= 2) {
        return;
    }
    slot = &object->transitionSlots[slotIndex];
    if (descriptor == 0) {
        slot->kind = 0;
        return;
    }
    if (descriptor->durationFrames == 0) {
        slot->kind = 0;
        return;
    }
    slot->kind = 1;
    slot->opacityScalingEnabled = descriptor->opacityScalingEnabled;
    slot->durationFrames = descriptor->durationFrames;
    slot->xOffset = descriptor->xOffset;
    slot->yOffset = descriptor->yOffset;
}
