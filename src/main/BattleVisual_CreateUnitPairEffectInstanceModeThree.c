#include "types.h"

typedef struct {
    u8 b0;
    u8 pad1[3];
    u32 w4;
    u32 w8;
    u32 h;
    u32 pad10[8];
} Req;

extern void MI_CpuFill8(void *, u32, u32);
extern u32 EfxPool_CreateInstance(Req *);

u32 BattleVisual_CreateUnitPairEffectInstanceModeThree(u32 a, u32 b, ...)
{
    Req r;

    MI_CpuFill8(&r, 0, 0x30);
    r.h = a;
    r.w4 = (u32)&b;
    r.w8 = 1;
    return EfxPool_CreateInstance(&r);
}
