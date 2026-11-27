#include "types.h"
typedef struct { s16 startX, startY, endX, endY; u32 f8; u32 interpolationMode; u16 stepCount; u16 elapsedSteps; } M;
extern s16 gFxSinCosFirstQuadrantView[];
extern s32 _s32_div_f(s32, s32);
extern void LineStepper_Step(void *);
BOOL MapView_UpdateMove(M *move, s16 *viewXOut, s16 *viewYOut)
{
    s32 t, dx, dy, startX, weightedDeltaX, weightedDeltaY;
    if (move->stepCount == 0) return 1;
    if (move->elapsedSteps == move->stepCount) {
        *viewXOut = move->endX;
        *viewYOut = move->endY;
        return 1;
    }
    move->elapsedSteps = move->elapsedSteps + 1;
    if (move->interpolationMode == 0) {
        startX = move->startX;
        dx = move->endX - startX;
        dy = move->endY - move->startY;
        t = (u16)_s32_div_f(move->elapsedSteps << 14, move->stepCount);
        t = gFxSinCosFirstQuadrantView[(t >> 4) * 2];
        weightedDeltaX = dx * t;
        weightedDeltaY = dy * t;
        *viewXOut = startX + (weightedDeltaX / 4096);
        *viewYOut = (weightedDeltaY / 4096) + move->startY;
    } else {
        LineStepper_Step((u8 *)move + 0x14);
        LineStepper_Step((u8 *)move + 0x2a);
        *viewXOut = *(s16 *)((u8 *)move + 0x14);
        *viewYOut = *(s16 *)((u8 *)move + 0x2a);
    }
    if (move->elapsedSteps != move->stepCount) return 0;
    move->stepCount = 0;
    *viewXOut = move->endX;
    *viewYOut = move->endY;
    return 1;
}
