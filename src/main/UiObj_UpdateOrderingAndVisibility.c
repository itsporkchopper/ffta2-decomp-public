#include "types.h"

typedef struct UiObjectOrderAccess {
    u8 pad0[4];
    u32 parent;
    u8 pad8[0x10];
    u8 childCount;
    u8 pad19[0x52];
    u8 processingSelector;
    u8 pad6c[0xc];
    u32 g0 : 2;
    u32 visible : 1;
    u32 orderDirty : 1;
    u32 childOrderDirty : 1;
} UiObjectOrderAccess;

typedef struct { UiObjectOrderAccess *registeredObjects[0x1c]; UiObjectOrderAccess *orderedObjects[0x1c]; } UiObjectRegistryAccess;

extern UiObjectRegistryAccess gUiObjectRegistry;
extern void UiObj_SortChildrenByPriority(UiObjectOrderAccess *parentNode);
extern void UiObj_RebuildOrderedRegistry(u32 a);
extern s32 UiObj_CompleteHideTransition(UiObjectOrderAccess *object);
extern UiObjectOrderAccess *UiObj_StepPreorderCursor(UiObjectOrderAccess *cursor, UiObjectOrderAccess **visitedObjectOut);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void UiObj_UpdateOrderingAndVisibility(u32 processingSelector)
{
    UiObjectOrderAccess *visitedObject;
    UiObjectRegistryAccess *registry = &gUiObjectRegistry;
    s32 registryOrderDirty = 0;
    s32 registryIndex;
    UiObjectOrderAccess *object;
    registryIndex = registryOrderDirty;
    goto c1;
b1:
    object = registry->registeredObjects[registryIndex];
    if (object == 0) goto x1;
    if (object->processingSelector != processingSelector) goto x1;
    if (object->orderDirty != 0) {
        object->orderDirty = 0;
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
    if (object->processingSelector != processingSelector) goto x2;
    if (UiObj_CompleteHideTransition(object) != 0) goto x2;
    if (object->childCount == 0) goto x2;
    for (;;) {
        object = UiObj_StepPreorderCursor(object, &visitedObject);
        if (object == 0) break;
        if (visitedObject == 0) continue;
        if (visitedObject->visible == 0) continue;
        if (visitedObject->processingSelector != processingSelector) continue;
        UiObj_CompleteHideTransition(visitedObject);
    }
x2:
    registryIndex++;
c2:
    if (registryIndex < 0x1c) goto b2;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
