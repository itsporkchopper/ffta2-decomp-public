#include "types.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
} UiHideTreeTransitionSlot;

typedef struct UiHideTreeObjectView {
    u32 f0;
    struct UiHideTreeObjectView *parent;
    struct UiHideTreeObjectView *child[4];
    u8 childCount;
    u8 traversalChildIndex;
    u8 pad1a[0x48 - 0x1a];
    UiHideTreeTransitionSlot transitionSlots[2];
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
} UiHideTreeObjectView;

typedef struct { u32 messageId, b, c; } UiHideTreeMessage;

extern const UiHideTreeMessage gUiObjectHideTreeMessageTemplate;
extern void UiObj_BeginVisibilityTransition(UiHideTreeObjectView *object, s32 show);
extern UiHideTreeObjectView *UiObj_StepPreorderCursor(UiHideTreeObjectView *treeCursor, UiHideTreeObjectView **visitedObjectOut);
extern void UiObj_CallHandler(UiHideTreeObjectView *object, UiHideTreeMessage *message);

void UiObj_HideTree(UiHideTreeObjectView *treeCursor)
{
    UiHideTreeMessage hideMessage = gUiObjectHideTreeMessageTemplate;
    UiHideTreeObjectView *visitedObject;

    UiObj_BeginVisibilityTransition(treeCursor, 0);
    if (treeCursor == 0 || treeCursor->childCount == 0) {
        return;
    }
    for (;;) {
        treeCursor = UiObj_StepPreorderCursor(treeCursor, &visitedObject);
        if (treeCursor == 0) {
            return;
        }
        if (visitedObject == 0) continue;
        UiObj_CallHandler(treeCursor, &hideMessage);
    }
}
