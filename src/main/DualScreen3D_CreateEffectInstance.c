#include "types.h"
extern struct { u16 h0; u16 p2; u32 f4; u32 f8; } gDualScreen3D;
extern void MI_CpuFill8(void *, s32, s32);
extern void EfxPool_CreateInstance(void *);
void DualScreen3D_CreateEffectInstance(void)
{
    struct { u32 a[12]; } s;
    if (gDualScreen3D.f8 == 0) return;
    MI_CpuFill8(&s, 0, 0x30);
    s.a[3] = gDualScreen3D.f8;
    EfxPool_CreateInstance(&s);
}
