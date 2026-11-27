#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "types.h"
typedef struct { u8 p0[0x10]; u8 *f10; u8 *f14; u32 *f18; u16 f1c; u8 f1e; u8 f1f; u32 f20; } O;
extern void Efx_ReleaseSpriteResourcePayload();
extern void MI_CpuCopy8();
extern u8 *Mem_AllocByCategory();
extern u32 Efx_FindResourceNodeByKeyParts();
u8 *Efx_ReadSpriteResourcePayload(O *o, u8 *in) {
    u8 *src;
    s32 i, n, j;
    Efx_ReleaseSpriteResourcePayload(o);
    MI_CpuCopy8(in, &o->f1c, 2);
    o->f1e = ((s8 *)in)[2];
    o->f1f = ((s8 *)in)[3];
    MI_CpuCopy8(in + 4, &o->f20, 4);
    src = in + 8;
    o->f10 = Mem_AllocByCategory(o->f1c << 7, 0);
    i = 0;
    goto c1;
b1:
    {
        MI_CpuCopy8(src, o->f10 + (i << 7), 0x40);
        MI_CpuCopy8(src + 0x40, o->f10 + (i << 7) + 0x40, 0x20);
        MI_CpuCopy8(src + 0x60, o->f10 + (i << 7) + 0x60, 4);
        MI_CpuCopy8(src + 0x64, o->f10 + (i << 7) + 0x64, 8);
        MI_CpuCopy8(src + 0x6c, o->f10 + (i << 7) + 0x6c, 4);
        src += 0x70;
        i++;
    }
c1:
    if (i < o->f1c) goto b1;
    o->f14 = Mem_AllocByCategory(o->f1e, 0);
    MI_CpuCopy8(src, o->f14, o->f1e);
    n = o->f1e;
    o->f18 = (u32 *)Mem_AllocByCategory(n << 2, 0);
    i = 0;
    goto c2;
b2:
    o->f18[i] = Efx_FindResourceNodeByKeyParts(0, 0x52, o->f14[i]);
    i++;
c2:
    if (i < o->f1e) goto b2;
    return src + n;
}
