#include "types.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
} UiShowTreeTransitionSlot;

typedef struct UiShowTreeObjectView {
    u32 f0;
    struct UiShowTreeObjectView *parent;
    struct UiShowTreeObjectView *child[4];
    u8 childCount;
    u8 traversalChildIndex;
    u8 pad1a[0x48 - 0x1a];
    UiShowTreeTransitionSlot transitionSlots[2];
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
    u32 destroyRequested : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiShowTreeObjectView;

typedef struct { u32 a, b, c; } V3;

extern void UiObj_SetVisible(UiShowTreeObjectView *object, s32 visibilityValue);
extern void UiObj_BeginVisibilityTransition(UiShowTreeObjectView *object, s32 show);
extern UiShowTreeObjectView *UiObj_StepPreorderCursor(UiShowTreeObjectView *treeCursor, UiShowTreeObjectView **visitedObjectOut);

void UiObj_ShowTree(UiShowTreeObjectView *treeCursor)
{
    UiShowTreeObjectView *visitedObject;

    if (treeCursor == 0) {
        return;
    }
    treeCursor->destroyRequested = 0;
    UiObj_SetVisible(treeCursor, 1);
    UiObj_BeginVisibilityTransition(treeCursor, 1);
    if (treeCursor->childCount == 0) {
        return;
    }
    for (;;) {
        treeCursor = UiObj_StepPreorderCursor(treeCursor, &visitedObject);
        if (treeCursor == 0) {
            return;
        }
        if (visitedObject == 0) continue;
        visitedObject->destroyRequested = 0;
        UiObj_SetVisible(visitedObject, 1);
        UiObj_BeginVisibilityTransition(visitedObject, 1);
    }
}
