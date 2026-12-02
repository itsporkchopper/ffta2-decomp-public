#include "ui_object.h"
#include "ui_object_message_template.h"




extern UiObjRegistry gUiObjectRegistry;
extern s32 UiObj_CallHandler(UiObj *object, void *message);
extern UiObj *UiObj_StepPreorderCursor(UiObj *cursor, UiObj **out);

#pragma opt_strength_reduction off
void UiObj_DispatchInputToActiveTrees(u32 processingSelector)
{
    UiObj *visitedNode;
    UiObjectMessageTemplate inputDispatchMessage = gUiObjInputDispatchMessageTemplate;
    UiObjRegistry *registry = &gUiObjectRegistry;
    s32 i = 0;
    UiObj *object;
    goto cond;
body:
    object = registry->orderedObjects[i];
    if (object == 0) goto next;
    if (object->parent != 0) return;
    if (object->transitionState != 3) goto next;
    if (object->dispatchSuppressed == 0 && object->treeSelector == processingSelector) {
        UiObj_CallHandler(object, &inputDispatchMessage);
    }
    if (object->childCount == 0) goto next;
    for (;;) {
        object = UiObj_StepPreorderCursor(object, &visitedNode);
        if (object == 0) break;
        if (visitedNode == 0) continue;
        if (visitedNode->dispatchSuppressed == 0 && visitedNode->treeSelector == processingSelector) {
            UiObj_CallHandler(visitedNode, &inputDispatchMessage);
        }
    }
next:
    i++;
cond:
    if (i < 0x1c) goto body;
}
#pragma opt_strength_reduction reset
