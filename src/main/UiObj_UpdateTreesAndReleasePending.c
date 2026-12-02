#include "ui_object.h"
#include "ui_object_message_template.h"



extern UiObjRegistry gUiObjectRegistry;
extern s32 UiObj_CallHandler(UiObj *object, void *message);
extern UiObj *UiObj_StepPreorderCursor(UiObj *treeCursor, UiObj **visitedObjectOut);
extern void UiObj_ReleaseTreeRecords(UiObj *treeRoot);
extern void UiElements_UpdateImageOffsets(void *elementStorage);

#pragma opt_strength_reduction off
void UiObj_UpdateTreesAndReleasePending(u32 processingSelector)
{
    UiObj *visitedObject;
    UiObjectMessageTemplate updateMessage = gUiObjUpdateMessageTemplate;
    UiObjRegistry *registry = &gUiObjectRegistry;
    s32 registryIndex = 0;
    UiObj *treeCursor;
    goto cond;
body:
    treeCursor = registry->orderedObjects[registryIndex];
    if (treeCursor == 0) goto next;
    if (treeCursor->parent != 0) return;
    if (treeCursor->releasePending != 0) {
        UiObj_ReleaseTreeRecords(treeCursor);
        goto next;
    }
    if (treeCursor->dispatchSuppressed == 0 && treeCursor->treeSelector == processingSelector) {
        UiObj_CallHandler(treeCursor, &updateMessage);
        if (treeCursor->elementStorage.drawElements != 0 && treeCursor->elementStorage.imageOffsetUpdatesEnabled != 0) {
            UiElements_UpdateImageOffsets(&((UiObj *)treeCursor)->elementStorage);
        }
    }
    if (treeCursor->childCount == 0) goto next;
    for (;;) {
        treeCursor = UiObj_StepPreorderCursor(treeCursor, &visitedObject);
        if (treeCursor == 0) break;
        if (visitedObject == 0) continue;
        if (visitedObject->dispatchSuppressed == 0 && visitedObject->treeSelector == processingSelector) {
            UiObj_CallHandler(visitedObject, &updateMessage);
            if (visitedObject->elementStorage.drawElements != 0 && visitedObject->elementStorage.imageOffsetUpdatesEnabled != 0) {
                UiElements_UpdateImageOffsets(&((UiObj *)visitedObject)->elementStorage);
            }
        }
    }
next:
    registryIndex++;
cond:
    if (registryIndex < 0x1c) goto body;
}
#pragma opt_strength_reduction reset
