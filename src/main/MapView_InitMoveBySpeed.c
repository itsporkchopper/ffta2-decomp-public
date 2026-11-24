#include "types.h"
typedef struct { s16 startX, startY, endX, endY; u32 f8; u32 interpolationMode; u16 stepCount; u16 elapsedSteps; } M;
extern void LineStepper_Init(void *, s32, s32, s32, s32);
extern s32 FX_Sqrt(s32);
void MapView_InitMoveBySpeed(M *move, s16 startX, s16 startY, s16 endX, s16 endY, u16 speed, s32 interpolationMode)
{
    s32 dy = (endY - startY) * 2;
    s32 dx = (endX - startX) * 2;
    s32 distanceFx12;
    move->startX = startX;
    move->startY = startY;
    move->endX = endX;
    move->endY = endY;
    move->elapsedSteps = 0;
    distanceFx12 = FX_Sqrt((dx * dx + dy * dy) << 12);
    move->stepCount = (u16)(speed - 1 + distanceFx12 / 4096) / speed;
    if (move->stepCount == 0) move->stepCount = 1;
    move->f8 = 1;
    move->interpolationMode = interpolationMode;
    if (interpolationMode != 1) return;
    LineStepper_Init((u8 *)move + 0x14, startX, 0, endX, (s16)move->stepCount);
    LineStepper_Init((u8 *)move + 0x2a, startY, 0, *(volatile s16 *)&endY, (s16)move->stepCount);
}
