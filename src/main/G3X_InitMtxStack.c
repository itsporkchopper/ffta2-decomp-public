#include "types.h"

extern s32 G3X_GetMtxStackLevelPV(u32 *);
extern s32 G3X_GetMtxStackLevelPJ(u32 *);

void G3X_InitMtxStack(void)
{
    u32 positionVectorStackLevel;
    u32 projectionStackLevel;
    *(vu32 *)0x4000600 |= 0x8000;
    while (G3X_GetMtxStackLevelPV(&positionVectorStackLevel) != 0) {
    }
    while (G3X_GetMtxStackLevelPJ(&projectionStackLevel) != 0) {
    }
    *(vu32 *)0x4000440 = 3;
    *(vu32 *)0x4000454 = 0;
    *(vu32 *)0x4000440 = 0;
    if (projectionStackLevel != 0) {
        *(vu32 *)0x4000448 = projectionStackLevel;
    }
    *(vu32 *)0x4000454 = 0;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000448 = positionVectorStackLevel;
    *(vu32 *)0x4000454 = 0;
}
