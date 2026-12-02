#include "types.h"

typedef struct {
    u8 p0[0x14];
    s32 closeRequested : 1;
    s32 f14_r : 31;
    u32 elapsedTimeBits;
    u8 p1[0xc];
    u32 displayInstance;
} UiResourceDisplayDrawDataView;

typedef struct {
    u8 p0[8];
    UiResourceDisplayDrawDataView *taskData;
} UiResourceDisplayDrawTaskView;

typedef struct {
    u8 p0[0x24];
    s32 translationX;
    s32 translationY;
    u32 pad;
} UiResourceDisplayTransformMatrix43View;

extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern void MTX_Identity43_(UiResourceDisplayTransformMatrix43View *matrixOut);
extern void MTX_Scale43_(UiResourceDisplayTransformMatrix43View *matrixOut, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);
extern void Graphics_DrawDisplayInstance(u32 displayInstance, UiResourceDisplayTransformMatrix43View *parentTransform, s32 animationVariantId, u32 animationTimeBits, s32 paletteTransfersEnabled, s32 drawDepthBias);

void UiWindow_DrawResourceRequestTask(UiResourceDisplayDrawTaskView *task)
{
    UiResourceDisplayTransformMatrix43View transformMatrix;
    s16 viewX;
    s16 viewY;
    UiResourceDisplayDrawDataView *drawData = task->taskData;
    if (drawData->closeRequested) {
        return;
    }
    Map_GetViewPosition(&viewX, &viewY);
    MTX_Identity43_(&transformMatrix);
    MTX_Scale43_(&transformMatrix, 0x1000, 0x1000, 0x80000);
    transformMatrix.translationX = viewX + 0x80;
    transformMatrix.translationY = viewY + 0x60;
    Graphics_DrawDisplayInstance(drawData->displayInstance, &transformMatrix, 0, drawData->elapsedTimeBits, 1, 0x7f800);
}
