#include "types.h"

typedef struct {
    u8 p0[0x1c];
    s16 x;
    s16 y;
    u8 p1[0x4a];
    u8 opacityFactor;
    u8 p2[0x19];
    s16 baseX;
    s16 baseY;
    u8 p3[0x1c];
    s32 commandElapsedSteps;
} UiSequenceStepObjectView;

typedef struct {
    u16 flags;
    u16 durationSteps;
    s16 offsetX;
    s16 offsetY;
} UiSequencePositionOpacityParametersView;

extern const s16 gFxSinCosTable[];
extern s32 _s32_div_f(s32 a, s32 b);

BOOL UiSequence_StepPositionAndOpacity(UiSequenceStepObjectView *sequenceObject, UiSequencePositionOpacityParametersView *positionOpacityParameters)
{
    s32 dx;
    s32 dy;
    u16 progressAngle;
    s16 m;
    if (sequenceObject == 0 || positionOpacityParameters == 0) {
        return 1;
    }
    if (sequenceObject->commandElapsedSteps >= positionOpacityParameters->durationSteps) {
        return 1;
    }
    sequenceObject->commandElapsedSteps++;
    if (positionOpacityParameters->flags & 1) {
        if (sequenceObject->commandElapsedSteps == positionOpacityParameters->durationSteps) {
            dx = 0;
            dy = 0;
        } else {
            progressAngle = _s32_div_f(sequenceObject->commandElapsedSteps << 14, positionOpacityParameters->durationSteps);
            dx = positionOpacityParameters->offsetX - ((positionOpacityParameters->offsetX * gFxSinCosTable[(progressAngle >> 4) * 2]) / 4096);
            dy = positionOpacityParameters->offsetY - ((positionOpacityParameters->offsetY * gFxSinCosTable[(progressAngle >> 4) * 2]) / 4096);
        }
        sequenceObject->x = sequenceObject->baseX + dx;
        sequenceObject->y = sequenceObject->baseY + dy;
    } else if (positionOpacityParameters->flags & 2) {
        if (sequenceObject->commandElapsedSteps == positionOpacityParameters->durationSteps) {
            dx = positionOpacityParameters->offsetX;
            dy = positionOpacityParameters->offsetY;
        } else {
            progressAngle = _s32_div_f(sequenceObject->commandElapsedSteps << 14, positionOpacityParameters->durationSteps);
            m = 0x1000 - gFxSinCosTable[(progressAngle >> 4) * 2 + 1];
            dx = (positionOpacityParameters->offsetX * m) / 4096;
            dy = (positionOpacityParameters->offsetY * m) / 4096;
        }
        sequenceObject->x = sequenceObject->baseX + dx;
        sequenceObject->y = sequenceObject->baseY + dy;
    }
    if (positionOpacityParameters->flags & 4) {
        sequenceObject->opacityFactor = _s32_div_f(sequenceObject->commandElapsedSteps << 7, positionOpacityParameters->durationSteps);
    } else if (positionOpacityParameters->flags & 8) {
        sequenceObject->opacityFactor = 0x80 - _s32_div_f(sequenceObject->commandElapsedSteps << 7, positionOpacityParameters->durationSteps);
    }
    return sequenceObject->commandElapsedSteps >= positionOpacityParameters->durationSteps;
}
