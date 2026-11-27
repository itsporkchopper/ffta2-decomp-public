#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u32 *p;
    u8 pad[4];
    u8 b8[4];
    u8 bc;
} O;

extern void MI_CpuCopy8(void *, void *, u32);
extern u32 *Mem_AllocByCategory(u32, u32);

u8 *EfxAux_ReadVectorComponentTrack(O *o, u8 *src)
{
    s32 i;

    MI_CpuCopy8(src, (u8 *)o + 8, 2);
    o->bc = src[2];
    src += 3;
    if (o->bc != 0) {
        o->p = Mem_AllocByCategory(o->bc << 3, 0);
        i = 0;
        goto cond;
    body:
        MI_CpuCopy8(src, &o->p[i * 2], 4);
        MI_CpuCopy8(src + 4, &o->p[i * 2 + 1], 4);
        src += 8;
        i++;
    cond:
        if (i < o->bc) goto body;
    }
    return src;
}
