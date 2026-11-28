#include "types.h"

typedef struct UiRenderContextAccess {
    u8 m[0x38];
    s32 renderCounter;
    u8 opacityFactor;
    u8 intensityFactor;
    u8 pad[2];
} UiRenderContextAccess;

typedef struct UiAncestorRenderEntry {
    void *ownerObject;
    UiRenderContextAccess context;
} UiAncestorRenderEntry;

typedef struct UiObjectRenderTreeAccess {
    u8 pad0[4];
    struct UiObjectRenderTreeAccess *parent;
    u8 pad8[0x10];
    u8 childCount;
    u8 pad19[0x52];
    u8 treeSelector;
    u8 pad6c[0xc];
    u32 g0 : 2;
    u32 visible : 1;
} UiObjectRenderTreeAccess;

typedef struct { UiObjectRenderTreeAccess *registeredObjects[0x1c]; UiObjectRenderTreeAccess *orderedObjects[0x1c]; } UiObjectRegistryAccess;

extern UiObjectRegistryAccess (gUiObjectRegistry);
extern void MTX_Identity43_(UiRenderContextAccess *matrix);
extern void MI_Copy48B(UiRenderContextAccess *source, UiRenderContextAccess *destination);
extern UiRenderContextAccess *UiObj_RenderWithContext(UiObjectRenderTreeAccess *object, UiRenderContextAccess *parentContext);
extern UiObjectRenderTreeAccess *UiObj_StepPreorderCursor(UiObjectRenderTreeAccess *cursor, UiObjectRenderTreeAccess **visitedObjectOut);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void UiObj_RenderMatchingRootTrees(u32 selector)
{
    UiAncestorRenderEntry ancestorContexts[4];
    UiObjectRenderTreeAccess *visitedObject;
    s32 registryIndex;
    UiObjectRenderTreeAccess *object;
    s32 ancestorContextIndex;
    s32 cursorChanged;
    signed long contextCount;
    UiRenderContextAccess *rootContext;
    s32 parentContextIndex;
    UiRenderContextAccess *renderedRootContext;
    UiObjectRenderTreeAccess *cursor;
    UiRenderContextAccess *savedRootContext;
    UiRenderContextAccess *renderedContext;
    ancestorContexts[0].ownerObject = (void *)0;
    MTX_Identity43_(&ancestorContexts[0].context);
    registryIndex = 0;
    rootContext = &ancestorContexts[0].context;
    rootContext->opacityFactor = 0x80;
    rootContext->intensityFactor = 0x80;
    rootContext->renderCounter = registryIndex;
    goto icond;
ibody:
    object = gUiObjectRegistry.orderedObjects[registryIndex];
    if (object == 0) goto inext;
    if (object->parent != 0) goto inext;
    if (object->visible == 0) goto inext;
    if (object->treeSelector != selector) goto inext;
    renderedRootContext = UiObj_RenderWithContext(object, rootContext);
    rootContext->renderCounter = renderedRootContext->renderCounter;
    if (object->childCount == 0) goto inext;
    savedRootContext = &ancestorContexts[1].context;
    ancestorContexts[1].ownerObject = object;
    MI_Copy48B(renderedRootContext, savedRootContext);
    savedRootContext->opacityFactor = renderedRootContext->opacityFactor;
    savedRootContext->intensityFactor = renderedRootContext->intensityFactor;
    savedRootContext->renderCounter = renderedRootContext->renderCounter;
    cursor = object;
    contextCount = 2;
    parentContextIndex = 1;
    for (;;) {
        object = UiObj_StepPreorderCursor(cursor, &visitedObject);
        if (object == 0) break;
        cursorChanged = 0;
        if (object != cursor) {
            ancestorContextIndex = 0;
            goto kcond;
kbody:
            {
                void *parentObject = visitedObject->parent;
                if (ancestorContexts[ancestorContextIndex].ownerObject == parentObject) {
                    parentContextIndex = ancestorContextIndex;
                    goto kdone;
                }
            }
            ancestorContextIndex++;
kcond:
            if (ancestorContextIndex < contextCount) goto kbody;
kdone:
            if (ancestorContextIndex == contextCount) {
                parentContextIndex = contextCount - 1;
            }
            contextCount = ancestorContextIndex + 1;
            cursor = object;
            cursorChanged = 1;
        }
        if (visitedObject == 0) continue;
        renderedContext = UiObj_RenderWithContext(visitedObject, &ancestorContexts[parentContextIndex].context);
        *(s32 *)((u8 *)&ancestorContexts[0].context.renderCounter + contextCount * 0x44) = renderedContext->renderCounter;
        ancestorContexts[0].context.renderCounter = renderedContext->renderCounter;
        if (cursorChanged == 0) continue;
        if (contextCount >= 4) continue;
        ancestorContexts[contextCount].ownerObject = visitedObject;
        {
            UiRenderContextAccess *savedContext = &ancestorContexts[contextCount].context;
            MI_Copy48B(renderedContext, savedContext);
            savedContext->opacityFactor = renderedContext->opacityFactor;
            savedContext->intensityFactor = renderedContext->intensityFactor;
            savedContext->renderCounter = renderedContext->renderCounter;
        }
        parentContextIndex = contextCount;
        contextCount++;
    }
inext:
    registryIndex++;
icond:
    if (registryIndex < 0x1c) goto ibody;
}
