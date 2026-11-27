#include "types.h"

typedef struct { u8 pad[8]; u8 a8, a9; u8 padb[6]; } E;
typedef struct {
    u8 pad[0x10];
    u16 n10, n12, n14;
    u16 fl : 1;
    E *p18;
} N;
extern void Efx_ClearSpriteSequenceResourcePayload(N *);
extern void MI_CpuCopy8(void *, void *, u32);
extern void *Mem_AllocByCategory(u32, u32);

#pragma opt_strength_reduction off
u8 *Efx_ReadSpriteSequenceResourcePayload(N *n, u8 *p) {
    u32 sz;
    s32 i;
    Efx_ClearSpriteSequenceResourcePayload(n);
    MI_CpuCopy8(p, &n->n10, 2);
    p += 2;
    sz = n->n10 << 4;
    if (n->fl != 0) {
        n->p18 = (E *)p;
        p += sz;
    } else {
        n->p18 = Mem_AllocByCategory(sz, 0);
        MI_CpuCopy8(p, n->p18, sz);
        p += sz;
    }
    i = 0;
    goto cond;
body:
    {
        E *e = &n->p18[i];
        if (e->a8 == 0) {
            n->n12 += e->a9;
            if (i < 0x20) n->n14 += e->a9;
        }
    }
    i++;
cond:
    if (i < n->n10) goto body;
    return p;
}
