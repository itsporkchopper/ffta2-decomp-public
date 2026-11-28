#include "types.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
} UiObjectVisibilityTransitionSlot;

typedef struct UiObjectTransitionAccess {
    u32 f0;
    struct UiObjectTransitionAccess *parent;
    struct UiObjectTransitionAccess *child[4];
    u8 childCount;
    u8 traversalChildIndex;
    u8 pad1a[0x48 - 0x1a];
    UiObjectVisibilityTransitionSlot transitionSlots[2];
    s32 transitionDurationFrames;
    s32 transitionStartFrame;
    s16 transitionCoefficientFx12;
    u8 transitionState;
    u8 activeTransitionIndex;
    u32 xyScaleFx12;
    s16 drawPriority;
    u8 pad6a[0x78 - 0x6a];
    u32 attached : 1;
    u32 b1 : 1;
    u32 visible : 1;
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

extern void UiObj_ConfigureTransitionSlot(UiObjectTransitionAccess *object, s32 slotIndex, void *descriptor);

void UiObj_ConfigureTransitions(UiObjectTransitionAccess *object, u8 *descriptors)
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
