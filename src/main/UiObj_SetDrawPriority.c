#include "types.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
} UiDrawPriorityTransitionSlotView;

typedef struct UiDrawPriorityObjectPrefixView {
    u32 f0;
    struct UiDrawPriorityObjectPrefixView *parent;
    struct UiDrawPriorityObjectPrefixView *child[4];
    u8 childCount;
    u8 traversalChildIndex;
    u8 pad1a[0x48 - 0x1a];
    UiDrawPriorityTransitionSlotView transitionSlots[2];
    s32 transitionDurationFrames;
    s32 transitionStartFrame;
    s16 transitionCoefficientFx12;
    u8 transitionState;
    u8 activeTransitionIndex;
    u32 xyScaleFx12;
    s16 drawPriority;
    u8 pad6a[0x78 - 0x6a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 registryOrderDirty : 1;
    u32 childOrderDirty : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiDrawPriorityObjectPrefixView;

typedef struct { u32 a, b, c; } V3;

void UiObj_SetDrawPriority(UiDrawPriorityObjectPrefixView *object, s16 drawPriority)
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
