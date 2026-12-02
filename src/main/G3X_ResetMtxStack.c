#include "types.h"

extern s32 G3X_GetMtxStackLevelPV(u32 *);
extern s32 G3X_GetMtxStackLevelPJ(u32 *);

void G3X_ResetMtxStack(void)
{
    u32 positionVectorStackLevel;
    u32 projectionStackLevel;
    vu32 *matrixRegisters;
    *(vu32 *)0x4000600 |= 0x8000;
    while (G3X_GetMtxStackLevelPV(&positionVectorStackLevel) != 0) {
    }
    while (G3X_GetMtxStackLevelPJ(&projectionStackLevel) != 0) {
    }
    matrixRegisters = (vu32 *)0x4000440;
    matrixRegisters[0] = 3;
    matrixRegisters[5] = 0;
    matrixRegisters[0] = 0;
    if (projectionStackLevel != 0) {
        matrixRegisters[2] = projectionStackLevel;
    }
    matrixRegisters[0] = 2;
    matrixRegisters[2] = positionVectorStackLevel;
    matrixRegisters[5] = 0;
}
