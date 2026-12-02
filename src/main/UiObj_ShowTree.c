#include "ui_object.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
} UiShowTreeTransitionSlot;



typedef struct { u32 a, b, c; } V3;

extern void UiObj_SetVisible(UiObj *object, s32 visibilityValue);
extern void UiObj_BeginVisibilityTransition(UiObj *object, s32 show);
extern UiObj *UiObj_StepPreorderCursor(UiObj *treeCursor, UiObj **visitedObjectOut);

void UiObj_ShowTree(UiObj *treeCursor)
{
    UiObj *visitedObject;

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
