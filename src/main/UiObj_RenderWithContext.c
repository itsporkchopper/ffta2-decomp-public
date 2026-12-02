#include "ui_object.h"
#include "ui_object_message_template.h"

typedef struct { s16 x, y; u8 opacityFactor; } UiTransitionRenderParameters;

typedef struct UiRenderContextAccess {
    u8 m[0x34];
    s32 drawDepthCursor;
    s32 renderCounter;
    u8 opacityFactor;
    u8 intensityFactor;
} UiRenderContextAccess;



typedef struct {
    u8 pad0[0x3c];
    u16 f3c;
    u16 yOffset;
    s32 drawDepthCursor;
    s32 renderCounter;
    u8 opacityFactor;
    u8 intensityFactor;
} UiRenderScratchAccess;

extern UiRenderScratchAccess gUiObjectPoolAndSavedRenderCounters;
typedef char UiRenderContextAccessSizeCheck[(sizeof(UiRenderContextAccess) == 0x40) ? 1 : -1];
UiRenderContextAccess gUiRenderScratchContext;
extern void G3_MultMtx43(void *matrix);
extern s32 G3X_GetClipMtx(void *matrixOut);
extern void MTX_Copy44To43_(void *sourceMatrix, void *destinationMatrix);
extern u8 *Graphics_GetProjectionMatrixStorage(void);
extern void G3_LoadMtx44(void *projectionMatrix);
extern void UiObj_GetTransitionRenderParameters(UiObj *object, UiTransitionRenderParameters *renderParametersOut);
extern s32 UiObj_CallHandler(UiObj *object, UiObjectMessageTemplate *message);
extern void UiElements_Draw(void *elementStorage, UiRenderContextAccess *renderContext, s32 xOffset, s32 yOffset, s32 xyScale);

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

UiRenderContextAccess *UiObj_RenderWithContext(UiObj *object, UiRenderContextAccess *parentContext)
{
    UiObjectMessageTemplate beforeRenderMessage = gUiObjectBeforeRenderMessageTemplate;
    UiObjectMessageTemplate afterRenderMessage = gUiObjectAfterRenderMessageTemplate;
    u32 clipMatrix[16];
    UiTransitionRenderParameters transitionParameters;
    s32 renderCounter;
    s32 pivotX;
    s32 pivotY;

    UiObj_GetTransitionRenderParameters(object, &transitionParameters);
    gUiObjectPoolAndSavedRenderCounters.opacityFactor = (transitionParameters.opacityFactor * parentContext->opacityFactor) >> 7;
    gUiObjectPoolAndSavedRenderCounters.f3c = 0;
    gUiObjectPoolAndSavedRenderCounters.yOffset = 0;
    renderCounter = parentContext->renderCounter;
    gUiObjectPoolAndSavedRenderCounters.renderCounter = renderCounter;
    gUiObjectPoolAndSavedRenderCounters.drawDepthCursor = object->renderDepthBase - renderCounter * 100;
    gUiObjectPoolAndSavedRenderCounters.intensityFactor = parentContext->intensityFactor;
    pivotX = object->pivotX;
    pivotY = object->pivotY;
    *(vu32 *)0x4000440 = 0;
    *(vu32 *)0x4000454 = 0;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    *(vu32 *)0x4000454 = 0;
    trans(transitionParameters.x + (object->x + pivotX), transitionParameters.y + (object->y + pivotY), 0);
    scale(object->xyScale, object->xyScale, 0x1000);
    trans(-pivotX, -pivotY, 0);
    G3_MultMtx43(parentContext);
    while (G3X_GetClipMtx(clipMatrix) != 0) {
    }
    MTX_Copy44To43_(clipMatrix, &gUiRenderScratchContext);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixStorage());
    *(vu32 *)0x4000440 = 2;
    object->renderContext = &gUiRenderScratchContext;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    G3_MultMtx43(&gUiRenderScratchContext);
    UiObj_CallHandler(object, &beforeRenderMessage);
    if (object->elementStorage.drawElements) {
        object->elementStorage.currentCellIndex = 0;
        UiElements_Draw(&object->elementStorage, object->renderContext, 0, 0, object->xyScale);
    }
    ((UiRenderContextAccess *)object->renderContext)->renderCounter += 1;
    ((UiRenderContextAccess *)object->renderContext)->drawDepthCursor -= 100;
    UiObj_CallHandler(object, &afterRenderMessage);
    *(vu32 *)0x4000448 = 1;
    ((UiRenderContextAccess *)object->renderContext)->renderCounter += 1;
    ((UiRenderContextAccess *)object->renderContext)->drawDepthCursor -= 100;
    object->postRenderDepthSnapshot = ((UiRenderContextAccess *)object->renderContext)->drawDepthCursor;
    object->renderContext = 0;
    return &gUiRenderScratchContext;
}
