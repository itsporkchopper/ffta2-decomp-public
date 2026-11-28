#include "types.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
} UiTransitionSlotAccess;

typedef struct UiObjectTransitionAccess {
    u32 f0;
    struct UiObjectTransitionAccess *parent;
    struct UiObjectTransitionAccess *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x48 - 0x1a];
    UiTransitionSlotAccess transitionSlots[2];
    s32 transitionDurationFrames;
    s32 transitionStartFrame;
    s16 transitionCoefficientFx12;
    u8 transitionState;
    u8 activeTransitionIndex;
    u32 f64;
    s16 f68;
    u8 pad6a[0x78 - 0x6a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiObjectTransitionAccess;

typedef struct { u32 a, b, c; } V3;

typedef struct {
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
    u8 f6;
} UiTransitionDescriptorAccess;

void UiObj_ConfigureTransitionSlot(UiObjectTransitionAccess *object, u32 slotIndex, UiTransitionDescriptorAccess *descriptor)
{
    UiTransitionSlotAccess *slot;

    if (object == 0) {
        return;
    }
    if (slotIndex >= 2) {
        return;
    }
    slot = &object->transitionSlots[slotIndex];
    if (descriptor == 0) {
        slot->transitionKind = 0;
        return;
    }
    if (descriptor->durationFrames == 0) {
        slot->transitionKind = 0;
        return;
    }
    slot->transitionKind = 1;
    slot->opacityScalingEnabled = descriptor->f6;
    slot->durationFrames = descriptor->durationFrames;
    slot->xOffset = descriptor->xOffset;
    slot->yOffset = descriptor->yOffset;
}
