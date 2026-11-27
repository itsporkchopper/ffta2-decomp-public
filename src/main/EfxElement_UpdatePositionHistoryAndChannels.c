#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { s32 x, y, z, d; } EfxRibbonPositionVectorCarrier;
typedef struct {
    u8 p0[8];
    u32 transformMatrixAddress;
    u8 pc[4];
    u8 *resourceParameters;
    u8 p14[0x14];
    u32 evaluationIndex;
    u8 p2c[0x14];
    u8 localPosition[0x10];
    EfxRibbonPositionVectorCarrier currentPosition;
    EfxRibbonPositionVectorCarrier previousPosition;
    u8 p70[0x1f8 - 0x70];
    EfxRibbonPositionVectorCarrier drawPosition;
    u8 p208[4];
    s32 depthSortOffset;
    s16 d[8];
    u8 p220[8];
    s16 positionHistoryX[0x80];
    s16 positionHistoryY[0x80];
    s16 ribbonPointX[0x20];
    s16 ribbonPointY[0x20];
} EfxRibbonPositionHistoryAccessView;
extern void Curve_EvaluateVector(EfxRibbonPositionVectorCarrier *, void *, u32);
extern void Vec3_AddTo(void *, void *);
extern void Mtx_SetCurrent(u32);
extern void Mtx_TransformPoint(void *, void *);
extern s32 Curve_EvaluateLinearIntegerChannel(void *, u32);
extern void EfxNode_ProcessActivationSlots(u32, void *);
void EfxElement_UpdatePositionHistoryAndChannels(EfxRibbonPositionHistoryAccessView *element)
{
    EfxRibbonPositionVectorCarrier positionSample;
    EfxRibbonPositionVectorCarrier *drawPositionOut;
    s32 i;
    u8 *resourceParameters;
    s16 historySampleX;
    s16 historySampleY;
    resourceParameters = element->resourceParameters;
    Curve_EvaluateVector(&positionSample, resourceParameters + 0x50, element->evaluationIndex);
    drawPositionOut = &element->drawPosition;
    *drawPositionOut = positionSample;
    Vec3_AddTo(drawPositionOut, element->localPosition);
    if (element->transformMatrixAddress != 0) {
        Mtx_SetCurrent(element->transformMatrixAddress);
        Mtx_TransformPoint(drawPositionOut, drawPositionOut);
    }
    element->previousPosition = element->currentPosition;
    element->currentPosition = element->drawPosition;
    i = 0x7f;
    goto c1;
b1: element->positionHistoryX[i] = element->positionHistoryX[i - 1];
    element->positionHistoryY[i] = element->positionHistoryY[i - 1];
    i--;
c1: if (i > 0) goto b1;
    historySampleX = element->drawPosition.x * 100 / 4096;
    historySampleY = element->drawPosition.y * 100 / 4096;
    element->positionHistoryX[0] = historySampleX << 5;
    element->positionHistoryY[0] = historySampleY << 5;
    element->ribbonPointX[0] = element->positionHistoryX[0];
    element->ribbonPointY[0] = element->positionHistoryY[0];
    i = 1;
    goto c2;
b2: if (i * resourceParameters[0x2b9] >= 0x80) {
        element->ribbonPointX[i] = element->positionHistoryX[0x7f];
        element->ribbonPointY[i] = element->positionHistoryY[0x7f];
    } else {
        element->ribbonPointX[i] = element->positionHistoryX[i * resourceParameters[0x2b9]];
        element->ribbonPointY[i] = element->positionHistoryY[i * resourceParameters[0x2b9]];
    }
    i++;
c2: if (i < resourceParameters[0x2b8]) goto b2;
    element->depthSortOffset = Curve_EvaluateLinearIntegerChannel(resourceParameters + 0xc8, element->evaluationIndex);
    i = 0;
    goto c3;
b3: element->d[i] = Curve_EvaluateLinearIntegerChannel(resourceParameters + 0xd8 + i * 16, element->evaluationIndex) << 5;
    i++;
c3: if (i < 3) goto b3;
    EfxNode_ProcessActivationSlots(2, element);
}
