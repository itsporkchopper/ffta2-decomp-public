#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#include "efx_element.h"
extern void Vec3_AddTo(void *, void *);
extern void Mtx_SetCurrent(void *);
extern void Mtx_TransformPoint(void *, void *);
extern s32 Curve_EvaluateLinearIntegerChannel(void *, u32);
void EfxElement_UpdatePositionHistoryAndChannels(EfxRibbonElement *element)
{
    EfxElementVec4 positionSample;
    EfxElementVec4 *drawPositionOut;
    s32 i;
    EfxRibbonElementResource *resourceParameters;
    s16 historySampleX;
    s16 historySampleY;
    resourceParameters = (EfxRibbonElementResource *)element->base.elementResource;
    positionSample = Curve_EvaluateVector(&resourceParameters->position, element->base.evaluationIndex);
    drawPositionOut = &element->drawPosition;
    *drawPositionOut = positionSample;
    Vec3_AddTo(drawPositionOut, &element->base.localPosition);
    if (element->base.transformMatrix != 0) {
        Mtx_SetCurrent(element->base.transformMatrix);
        Mtx_TransformPoint(drawPositionOut, drawPositionOut);
    }
    element->base.previousPosition = element->base.currentPosition;
    element->base.currentPosition = element->drawPosition;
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
b2: if (i * resourceParameters->historyStride >= 0x80) {
        element->ribbonPointX[i] = element->positionHistoryX[0x7f];
        element->ribbonPointY[i] = element->positionHistoryY[0x7f];
    } else {
        element->ribbonPointX[i] = element->positionHistoryX[i * resourceParameters->historyStride];
        element->ribbonPointY[i] = element->positionHistoryY[i * resourceParameters->historyStride];
    }
    i++;
c2: if (i < resourceParameters->pointCount) goto b2;
    element->depthSortOffset = Curve_EvaluateLinearIntegerChannel(&resourceParameters->depthSortOffset, element->base.evaluationIndex);
    i = 0;
    goto c3;
b3: element->halfWidths[i] = Curve_EvaluateLinearIntegerChannel(&resourceParameters->halfWidths[i], element->base.evaluationIndex) << 5;
    i++;
c3: if (i < 3) goto b3;
    EfxNode_ProcessActivationSlots(2, &element->base);
}
