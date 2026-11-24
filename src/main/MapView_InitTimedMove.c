#include "types.h"
typedef struct { s16 startX, startY, endX, endY; u32 f8; u32 interpolationMode; u16 stepCount; u16 elapsedSteps; } M;
extern void LineStepper_Init(void *, s32, s32, s32, s32);
void MapView_InitTimedMove(M *move, s16 startX, s16 startY, s16 endX, s16 endY, u16 stepCount, s32 interpolationMode)
{
    move->startX = startX;
    move->startY = startY;
    move->endX = endX;
    move->endY = endY;
    move->elapsedSteps = 0;
    move->stepCount = stepCount;
    move->f8 = 0;
    move->interpolationMode = interpolationMode;
    if (interpolationMode != 1) return;
    LineStepper_Init((u8 *)move + 0x14, startX, 0, endX, (s16)stepCount);
    LineStepper_Init((u8 *)move + 0x2a, startY, 0, endY, (s16)stepCount);
}
