#include "types.h"

typedef struct { s16 x, y; u8 opacityFactor; } UiTransitionRenderParameters;
typedef struct { u32 messageId, b, c; } UiObjectMessageAccess;

typedef struct UiRenderContextAccess {
    u8 m[0x34];
    s32 f34;
    s32 renderCounter;
    u8 opacityFactor;
    u8 intensityFactor;
} UiRenderContextAccess;

typedef struct UiObjectRenderAccess {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad20[4];
    u8 f24[0x12];
    u8 processedCellCount;
    u8 pad37[9];
    u32 drawElements : 1;
    u32 f40r : 31;
    UiRenderContextAccess *renderContext;
    u8 pad48[0x1c];
    s32 xyScale;
    s16 drawPriority;
    s16 f6a;
    s16 pivotX;
    s16 pivotY;
    s32 f70;
    s32 f74;
} UiObjectRenderAccess;

typedef struct {
    u8 pad0[0x3c];
    u16 f3c;
    u16 yOffset;
    s32 f40;
    s32 renderCounter;
    u8 opacityFactor;
    u8 intensityFactor;
} UiRenderScratchAccess;

extern UiObjectMessageAccess gUiObjectBeforeRenderMessageTemplate;
extern UiObjectMessageAccess gUiObjectAfterRenderMessageTemplate;
extern UiRenderScratchAccess gUiObjectPoolAndSavedRenderCounters;
extern UiRenderContextAccess gUiRenderScratchContext;
extern void G3_MultMtx43(void *m);
extern s32 G3X_GetClipMtx(void *buf);
extern void MTX_Copy44To43_(void *src, void *dst);
extern void Graphics_GetProjectionMatrixStorage(void);
extern void G3_LoadMtx44(void);
extern void UiObj_GetTransitionRenderParameters(UiObjectRenderAccess *o, UiTransitionRenderParameters *out);
extern s32 UiObj_CallHandler(UiObjectRenderAccess *o, UiObjectMessageAccess *v);
extern void UiElements_Draw(void *a, UiRenderContextAccess *b, s32 x, s32 y, s32 z);

static inline void trans(s32 x, s32 y, s32 z)
{
    *(vu32 *)0x4000470 = x;
    *(vu32 *)0x4000470 = y;
    *(vu32 *)0x4000470 = z;
}

static inline void scale(s32 x, s32 y, s32 z)
{
    *(vu32 *)0x400046c = x;
    *(vu32 *)0x400046c = y;
    *(vu32 *)0x400046c = z;
}

UiRenderContextAccess *UiObj_RenderWithContext(UiObjectRenderAccess *object, UiRenderContextAccess *parentContext)
{
    UiObjectMessageAccess beforeRenderMessage = gUiObjectBeforeRenderMessageTemplate;
    UiObjectMessageAccess afterRenderMessage = gUiObjectAfterRenderMessageTemplate;
    u32 clipMatrix[16];
    UiTransitionRenderParameters out;
    s32 renderCounter;
    s32 pivotX;
    s32 pivotY;

    UiObj_GetTransitionRenderParameters(object, &out);
    gUiObjectPoolAndSavedRenderCounters.opacityFactor = (out.opacityFactor * parentContext->opacityFactor) >> 7;
    gUiObjectPoolAndSavedRenderCounters.f3c = 0;
    gUiObjectPoolAndSavedRenderCounters.yOffset = 0;
    renderCounter = parentContext->renderCounter;
    gUiObjectPoolAndSavedRenderCounters.renderCounter = renderCounter;
    gUiObjectPoolAndSavedRenderCounters.f40 = object->f70 - renderCounter * 100;
    gUiObjectPoolAndSavedRenderCounters.intensityFactor = parentContext->intensityFactor;
    pivotX = object->pivotX;
    pivotY = object->pivotY;
    *(vu32 *)0x4000440 = 0;
    *(vu32 *)0x4000454 = 0;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    *(vu32 *)0x4000454 = 0;
    trans(out.x + (object->x + pivotX), out.y + (object->y + pivotY), 0);
    scale(object->xyScale, object->xyScale, 0x1000);
    trans(-pivotX, -pivotY, 0);
    G3_MultMtx43(parentContext);
    while (G3X_GetClipMtx(clipMatrix) != 0) {
    }
    MTX_Copy44To43_(clipMatrix, &gUiRenderScratchContext);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    Graphics_GetProjectionMatrixStorage();
    G3_LoadMtx44();
    *(vu32 *)0x4000440 = 2;
    object->renderContext = &gUiRenderScratchContext;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    G3_MultMtx43(&gUiRenderScratchContext);
    UiObj_CallHandler(object, &beforeRenderMessage);
    if (object->drawElements) {
        object->processedCellCount = 0;
        UiElements_Draw(object->f24, object->renderContext, 0, 0, object->xyScale);
    }
    object->renderContext->renderCounter += 1;
    object->renderContext->f34 -= 100;
    UiObj_CallHandler(object, &afterRenderMessage);
    *(vu32 *)0x4000448 = 1;
    object->renderContext->renderCounter += 1;
    object->renderContext->f34 -= 100;
    object->f74 = object->renderContext->f34;
    object->renderContext = 0;
    return &gUiRenderScratchContext;
}
