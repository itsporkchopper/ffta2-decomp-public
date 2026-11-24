#include "types.h"

extern s32 G3X_GetMtxStackLevelPV(u32 *);
extern s32 G3X_GetMtxStackLevelPJ(u32 *);

void G3X_ResetMtxStack(void)
{
    u32 b;
    u32 a;
    vu32 *p;
    *(vu32 *)0x4000600 |= 0x8000;
    while (G3X_GetMtxStackLevelPV(&b) != 0) {
    }
    while (G3X_GetMtxStackLevelPJ(&a) != 0) {
    }
    p = (vu32 *)0x4000440;
    p[0] = 3;
    p[5] = 0;
    p[0] = 0;
    if (a != 0) {
        p[2] = a;
    }
    p[0] = 2;
    p[2] = b;
    p[5] = 0;
}
