#include "types.h"

extern s32 G3X_GetMtxStackLevelPV(u32 *);
extern s32 G3X_GetMtxStackLevelPJ(u32 *);

void G3X_InitMtxStack(void)
{
    u32 b;
    u32 a;
    *(vu32 *)0x4000600 |= 0x8000;
    while (G3X_GetMtxStackLevelPV(&b) != 0) {
    }
    while (G3X_GetMtxStackLevelPJ(&a) != 0) {
    }
    *(vu32 *)0x4000440 = 3;
    *(vu32 *)0x4000454 = 0;
    *(vu32 *)0x4000440 = 0;
    if (a != 0) {
        *(vu32 *)0x4000448 = a;
    }
    *(vu32 *)0x4000454 = 0;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000448 = b;
    *(vu32 *)0x4000454 = 0;
}
