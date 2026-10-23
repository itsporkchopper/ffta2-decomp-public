#include "types.h"

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

extern s16 data_02114774[];

void func_ov000_01ffd46c(u32 *ang, s32 *m)
{
    u32 a0 = (u16)ang[0];
    u32 a1 = (u16)ang[1];
    u32 a2 = (u16)ang[2];
    s32 sA = data_02114774[(a0 >> 4) * 2];
    s32 cA = data_02114774[(a0 >> 4) * 2 + 1];
    s32 sB = data_02114774[(a1 >> 4) * 2];
    s32 cB = data_02114774[(a1 >> 4) * 2 + 1];
    s32 sC = data_02114774[(a2 >> 4) * 2];
    s32 cC = data_02114774[(a2 >> 4) * 2 + 1];
    s32 P, S;
    P = fxm(sA, sB);
    S = fxm(sB, cA);
    m[0] = fxm(cB, cC);
    m[4] = -fxm(cB, sC);
    m[8] = sB;
    m[12] = 0;
    m[1] = fxm(cA, sC) + fxm(P, cC);
    m[5] = fxm(cA, cC) - fxm(P, sC);
    m[9] = -fxm(sA, cB);
    m[13] = 0;
    m[2] = fxm(sA, sC) - fxm(S, cC);
    m[6] = fxm(sA, cC) + fxm(S, sC);
    m[10] = fxm(cA, cB);
    m[14] = 0;
    m[3] = 0;
    m[7] = 0;
    m[11] = 0;
    m[15] = 0x1000;
}
