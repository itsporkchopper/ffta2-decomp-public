#include "types.h"

typedef struct UiObjectTreeUpdatePrefixView {
    u8 pad0[4];
    u32 parentAddress;
    u8 pad8[0x10];
    u8 childCount;
    u8 pad19[0x27];
    u32 drawElements : 1;
    u32 h1 : 1;
    u32 imageOffsetUpdatesEnabled : 1;
    u32 h3 : 29;
    u8 pad44[0x1e];
    u8 f62;
    u8 pad63[8];
    u8 processingSelector;
    u8 pad6c[0xc];
    u32 g0 : 6;
    u32 releasePending : 1;
    u32 g7 : 1;
} UiObjectTreeUpdatePrefixView;

typedef struct { u32 messageId, b, c; } UiObjectTreeUpdateMessage;
typedef struct { u8 pad[0x70]; UiObjectTreeUpdatePrefixView *orderedObjects[0x1c]; } UiObjectTreeUpdateRegistryPrefixView;

extern const UiObjectTreeUpdateMessage gUiObjUpdateMessageTemplate;
extern UiObjectTreeUpdateRegistryPrefixView gUiObjectRegistry;
extern s32 UiObj_CallHandler(UiObjectTreeUpdatePrefixView *object, void *message);
extern UiObjectTreeUpdatePrefixView *UiObj_StepPreorderCursor(UiObjectTreeUpdatePrefixView *treeCursor, UiObjectTreeUpdatePrefixView **visitedObjectOut);
extern void UiObj_ReleaseTreeRecords(UiObjectTreeUpdatePrefixView *treeRoot);
extern void UiElements_UpdateImageOffsets(void *elementStorage);

#pragma opt_strength_reduction off
void UiObj_UpdateTreesAndReleasePending(u32 processingSelector)
{
    UiObjectTreeUpdatePrefixView *visitedObject;
    UiObjectTreeUpdateMessage updateMessage = gUiObjUpdateMessageTemplate;
    UiObjectTreeUpdateRegistryPrefixView *registry = &gUiObjectRegistry;
    s32 registryIndex = 0;
    UiObjectTreeUpdatePrefixView *treeCursor;
    goto cond;
body:
    treeCursor = registry->orderedObjects[registryIndex];
    if (treeCursor == 0) goto next;
    if (treeCursor->parentAddress != 0) return;
    if (treeCursor->releasePending != 0) {
        UiObj_ReleaseTreeRecords(treeCursor);
        goto next;
    }
    if (treeCursor->g7 == 0 && treeCursor->processingSelector == processingSelector) {
        UiObj_CallHandler(treeCursor, &updateMessage);
        if (treeCursor->drawElements != 0 && treeCursor->imageOffsetUpdatesEnabled != 0) {
            UiElements_UpdateImageOffsets((u8 *)treeCursor + 0x24);
        }
    }
    if (treeCursor->childCount == 0) goto next;
    for (;;) {
        treeCursor = UiObj_StepPreorderCursor(treeCursor, &visitedObject);
        if (treeCursor == 0) break;
        if (visitedObject == 0) continue;
        if (visitedObject->g7 == 0 && visitedObject->processingSelector == processingSelector) {
            UiObj_CallHandler(visitedObject, &updateMessage);
            if (visitedObject->drawElements != 0 && visitedObject->imageOffsetUpdatesEnabled != 0) {
                UiElements_UpdateImageOffsets((u8 *)visitedObject + 0x24);
            }
        }
    }
next:
    registryIndex++;
cond:
    if (registryIndex < 0x1c) goto body;
}
#pragma opt_strength_reduction reset
