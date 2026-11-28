#include "types.h"

typedef struct {
    void *descriptor;
    void *owner;
    u32 opacityWeight : 8;
    u32 intensityWeight : 8;
    u32 f8_2 : 3;
    u32 kind : 3;
    u32 enabled : 1;
    u32 f23 : 1;
    u32 f24 : 2;
    u32 f26 : 1;
    u32 intensityHalved : 1;
    u32 f28 : 1;
    u32 f29 : 1;
    u32 boundsCollectionEnabled : 1;
    u32 drawDepthCaptureEnabled : 1;
    s16 x;
    s16 y;
    u16 width;
    u16 height;
    u8 pad14[4];
    s32 f18;
} UiElementDrawAccess;

typedef struct {
    u32 f0;
    UiElementDrawAccess **elements;
    u32 elementCount;
    u8 padc[0xc];
    s32 capturedDrawDepth;
} UiElementStorageAccess;

typedef struct {
    u8 pad0[0x24];
    s32 translationX;
    s32 translationY;
    u8 pad2c[8];
    s32 drawDepth;
    s32 renderCounter;
    u8 opacityFactor;
    u8 intensityFactor;
    u8 opacity;
    u8 intensity;
} UiElementRenderContextAccess;

typedef struct {
    s16 x, y, right, bottom;
} UiElementBounds;

typedef struct {
    u8 pad0[8];
    u16 x0;
    u16 y0;
    u8 padc[8];
    u16 x1;
    u8 pad16[0x18];
    u16 y3;
} UiQuadPositionAccess;

typedef struct {
    UiElementBounds bounds;
    UiQuadPositionAccess vertices;
} UiElementDrawScratch;

extern void ObjBounds_Append(UiElementBounds *bounds);
extern void UiElement_InvokeDrawCallback(UiElementDrawAccess *element, UiElementRenderContextAccess *renderContext);
extern void UiText_DrawElement(UiElementDrawAccess *element, UiElementRenderContextAccess *renderContext);
extern void UiImage_DrawQuad(UiElementDrawAccess *element, UiElementRenderContextAccess *renderContext, UiQuadPositionAccess *vertices);

void UiElements_Draw(UiElementStorageAccess *storage, UiElementRenderContextAccess *renderContext, s32 dx, s32 dy, s32 xyScale)
{
    UiElementDrawScratch scratch;
    UiElementDrawAccess *element;
    u32 elementIndex;
    s32 scaleForClipping;
    s32 translatedOriginX;
    s32 translatedOriginY;

    if (renderContext->opacityFactor <= 4) {
        return;
    }
    elementIndex = 0;
    scratch.vertices.x0 = 0;
    scratch.vertices.y0 = 0;
    scratch.vertices.x1 = 0;
    scratch.vertices.y3 = 0;
    translatedOriginX = renderContext->translationX + dx;
    translatedOriginY = renderContext->translationY + dy;
    scaleForClipping = *(volatile s32 *)&xyScale;
    goto cond;
body:
    element = storage->elements[elementIndex];
    if (element->enabled == 0) goto next;
    scratch.bounds.x = translatedOriginX + element->x;
    scratch.bounds.y = translatedOriginY + element->y;
    scratch.bounds.right = scratch.bounds.x + element->width;
    scratch.bounds.bottom = scratch.bounds.y + element->height;
    if (scaleForClipping == 0x1000) {
        if (scratch.bounds.x < 0x100 && scratch.bounds.y < 0xc0 && scratch.bounds.right > 0 && scratch.bounds.bottom > 0) goto draw;
        renderContext->renderCounter++;
        renderContext->drawDepth -= 100;
        goto next;
    }
draw:
    renderContext->opacity = (s32)(renderContext->opacityFactor * element->opacityWeight) >> 7;
    renderContext->intensity = (s32)(renderContext->intensityFactor * element->intensityWeight) >> 7;
    if (renderContext->opacity == 0) goto next;
    if (element->intensityHalved) {
        renderContext->intensity = renderContext->intensity >> 1;
    }
    switch (element->kind) {
    case 0:
        break;
    case 1:
        if (element->boundsCollectionEnabled) {
            ObjBounds_Append(&scratch.bounds);
        }
        if (element->drawDepthCaptureEnabled) {
            storage->capturedDrawDepth = renderContext->drawDepth;
        }
        if (element->f18 != 0) {
            UiElement_InvokeDrawCallback(element, renderContext);
        }
        break;
    case 3:
        UiText_DrawElement(element, renderContext);
        break;
    case 2:
        UiImage_DrawQuad(element, renderContext, &scratch.vertices);
        break;
    case 4:
        break;
    }
    renderContext->renderCounter++;
    renderContext->drawDepth -= 100;
next:
    elementIndex++;
cond:
    if (elementIndex < storage->elementCount) goto body;
}
