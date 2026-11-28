#include "types.h"

typedef struct UiRequestElementKindPrefixView {
    u8 pad0[8];
    u32 pad : 19;
    u32 elementKind : 3;
    u32 rest : 10;
} UiRequestElementKindPrefixView;

typedef struct UiRequestLayoutHeaderPrefixView {
    u8 pad0[4];
    s16 originX;
    s16 originY;
    u16 width;
    u16 height;
} UiRequestLayoutHeaderPrefixView;

typedef struct UiRequestOpenStatePrefixView {
    u8 pad0[0x1c];
    s16 xPosition;
    s16 yPosition;
    u8 pad20[0x24 - 0x20];
    u8 elementStoragePrefix[8];
    u32 elementCount;
    u8 pad30[0x6a - 0x30];
    u8 opacityFactorQ7;
    u8 pad6b[0x80 - 0x6b];
    u8 requestKind, layoutId, relativePolygonIdOverride, f83;
    s16 sequenceBaseX;
    s16 sequenceBaseY;
    u8 pad88[0x98 - 0x88];
    u32 layoutResource;
    u8 pad9c[0xa3 - 0x9c];
    u8 requestLifecycleState;
    u32 commandElapsedSteps;
    u32 fa8;
} UiRequestOpenStatePrefixView;

extern void UiWindow_StartTextRequest(UiRequestOpenStatePrefixView *requestWindow);
extern void UiWindow_StartChoiceRequest(UiRequestOpenStatePrefixView *requestWindow);
extern void UiWindow_OpenQueuedMessageRequest(UiRequestOpenStatePrefixView *requestWindow);
extern void UiWindow_OpenLoadedMessageRequest(UiRequestOpenStatePrefixView *requestWindow);
extern void UiWindow_ShowRequestTree(UiRequestOpenStatePrefixView *requestWindow);
extern UiRequestLayoutHeaderPrefixView *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, u32 layoutId, UiRequestOpenStatePrefixView *parentObject);
extern UiRequestElementKindPrefixView *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiImage_SetRelativePolygonId(UiRequestElementKindPrefixView *imageElement, u32 relativePolygonId);
extern void UiObj_SetRect(UiRequestOpenStatePrefixView *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ShowTree(UiRequestOpenStatePrefixView *object);

static inline UiRequestLayoutHeaderPrefixView *lk(UiRequestOpenStatePrefixView *requestWindow, u32 layoutResource, u32 layoutId)
{
    if (requestWindow == 0) return 0;
    return UiElements_BuildFromLayout(requestWindow->elementStoragePrefix, layoutResource, layoutId, requestWindow);
}

void UiWindow_OpenRequest(UiRequestOpenStatePrefixView *requestWindow)
{
    UiRequestLayoutHeaderPrefixView *layoutHeader;
    u32 elementId;
    requestWindow->fa8 &= ~2;
    switch (requestWindow->requestKind - 0x80) {
    case 0:
        UiWindow_StartTextRequest(requestWindow);
        return;
    case 1:
        UiWindow_StartChoiceRequest(requestWindow);
        return;
    case 2:
        UiWindow_OpenQueuedMessageRequest(requestWindow);
        return;
    case 3:
        UiWindow_OpenLoadedMessageRequest(requestWindow);
        return;
    case 4:
        UiWindow_ShowRequestTree(requestWindow);
        return;
    }
    requestWindow->sequenceBaseX = requestWindow->xPosition;
    requestWindow->sequenceBaseY = requestWindow->yPosition;
    layoutHeader = lk(requestWindow, requestWindow->layoutResource, requestWindow->layoutId);
    if (requestWindow->relativePolygonIdOverride != 0xff) {
        elementId = 0;
        goto cond;
    body:
        {
            UiRequestElementKindPrefixView *runtimeElement = UiElement_FindById(requestWindow->elementStoragePrefix, elementId);
            if (runtimeElement->elementKind == 2) UiImage_SetRelativePolygonId(runtimeElement, requestWindow->relativePolygonIdOverride);
            elementId++;
        }
    cond:
        if (elementId < requestWindow->elementCount) goto body;
    }
    requestWindow->requestLifecycleState = 1;
    requestWindow->commandElapsedSteps = 0;
    requestWindow->opacityFactorQ7 = 0;
    UiObj_SetRect(requestWindow, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
    UiObj_ShowTree(requestWindow);
}
