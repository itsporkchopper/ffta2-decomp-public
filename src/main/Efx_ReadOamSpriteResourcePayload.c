#include "types.h"

typedef struct {
    u8 f0;
    u8 pad[3];
    u8 *f4;
} E;

typedef struct {
    u32 pad[4];
    u8 f10;
    u8 pad1[3];
    E *f14;
    u32 f18;
    u8 *f1c;
    s32 f20;
} S;

extern void Efx_ReleaseOamSpriteResourcePayload(S *s);
extern void MI_CpuCopy8(u8 *src, void *dst, u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void *Mem_AllocByCategory(u32 n, u32 b);
extern void *Mem_AllocSigned(s32 a, u32 n);
extern s32 Heap_AllocById(s32 a, u32 n);
extern void TransferQueue_PushAndFree(s32 a, s32 b, u8 *c, u32 d);
extern s32 gEfxOamSpriteGraphicsHeapSelector;

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
u8 *Efx_ReadOamSpriteResourcePayload(S *s, u8 *p)
{
    u32 ten;
    s32 i;
    s32 j;
    E *base;
    u8 *c;
    E *e;
    u8 *it;
    u32 n;
    Efx_ReleaseOamSpriteResourcePayload(s);
    MI_CpuCopy8(p, &s->f10, 1);
    c = p + 1;
    s->f14 = Mem_AllocByCategory(s->f10 << 3, 0);
    MI_CpuFill8(s->f14, 0, s->f10 << 3);
    i = 0;
    ten = 10;
    goto icond;
ibody:
    {
        base = s->f14;
        e = (E *)((u8 *)base + (i << 3));
        MI_CpuCopy8(c, e, 1);
        c++;
        {
            u8 *q = Mem_AllocByCategory(*((u8 *)base + (i << 3)) << 4, 0);
            e->f4 = q;
            MI_CpuFill8(q, 0, *((u8 *)base + (i << 3)) << 4);
        }
        j = 0;
        goto jcond;
    jbody:
        {
            it = e->f4 + j * 16;
            MI_CpuCopy8(c, it, ten);
            MI_CpuCopy8(c + 11, it + 10, 3);
            MI_CpuCopy8(c + 15, it + 13, 3);
            c += 0x14;
            j++;
        }
    jcond:
        if (j < e->f0) goto jbody;
    }
    i++;
icond:
    if (i < s->f10) goto ibody;
    MI_CpuCopy8(c, &s->f18, 4);
    c += 4;
    s->f1c = Mem_AllocSigned(5, s->f18);
    MI_CpuCopy8(c, s->f1c, s->f18);
    n = s->f18;
    if (gEfxOamSpriteGraphicsHeapSelector == 4) {
        s->f20 = Heap_AllocById(4, n);
        TransferQueue_PushAndFree(0x13, s->f20, s->f1c, s->f18);
        s->f1c = 0;
    } else {
        s->f20 = Heap_AllocById(6, n);
        TransferQueue_PushAndFree(0x21, s->f20, s->f1c, s->f18);
        s->f1c = 0;
    }
    return c + n;
}
