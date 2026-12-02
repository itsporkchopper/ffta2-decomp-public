#include "ui_object.h"
#include "ui_object_message_template.h"

typedef struct {
    u8 transitionKind;
    u8 opacityScalingEnabled : 1;
    u8 padf : 7;
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
} UiHideTreeTransitionSlot;




extern void UiObj_BeginVisibilityTransition(UiObj *object, s32 show);
extern UiObj *UiObj_StepPreorderCursor(UiObj *treeCursor, UiObj **visitedObjectOut);
extern void UiObj_CallHandler(UiObj *object, UiObjectMessageTemplate *message);

void UiObj_HideTree(UiObj *treeCursor)
{
    UiObjectMessageTemplate hideMessage = gUiObjectHideTreeMessageTemplate;
    UiObj *visitedObject;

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
