#include "ui_object.h"




extern UiObjRegistry gUiObjectRegistry;
extern void UiObj_SortChildrenByPriority(UiObj *parentNode);
extern void UiObj_RebuildOrderedRegistry(u32 a);
extern s32 UiObj_CompleteHideTransition(UiObj *object);
extern UiObj *UiObj_StepPreorderCursor(UiObj *cursor, UiObj **visitedObjectOut);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void UiObj_UpdateOrderingAndVisibility(u32 processingSelector)
{
    UiObj *visitedObject;
    UiObjRegistry *registry = &gUiObjectRegistry;
    s32 registryOrderDirty = 0;
    s32 registryIndex;
    UiObj *object;
    registryIndex = registryOrderDirty;
    goto c1;
b1:
    object = registry->registeredObjects[registryIndex];
    if (object == 0) goto x1;
    if (object->treeSelector != processingSelector) goto x1;
    if (object->registryOrderDirty != 0) {
        object->registryOrderDirty = 0;
        registryOrderDirty = 1;
    }
    if (object->childOrderDirty == 0) goto x1;
    UiObj_SortChildrenByPriority(object);
    object->childOrderDirty = 0;
x1:
    registryIndex++;
c1:
    if (registryIndex < 0x1c) goto b1;
    if (registryOrderDirty != 0) {
        UiObj_RebuildOrderedRegistry(processingSelector);
    }
    registryIndex = 0;
    goto c2;
b2:
    object = registry->orderedObjects[registryIndex];
    if (object == 0) goto x2;
    if (object->parent != 0) return;
    if (object->visible == 0) goto x2;
    if (object->treeSelector != processingSelector) goto x2;
    if (UiObj_CompleteHideTransition(object) != 0) goto x2;
    if (object->childCount == 0) goto x2;
    for (;;) {
        object = UiObj_StepPreorderCursor(object, &visitedObject);
        if (object == 0) break;
        if (visitedObject == 0) continue;
        if (visitedObject->visible == 0) continue;
        if (visitedObject->treeSelector != processingSelector) continue;
        UiObj_CompleteHideTransition(visitedObject);
    }
x2:
    registryIndex++;
c2:
    if (registryIndex < 0x1c) goto b2;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
