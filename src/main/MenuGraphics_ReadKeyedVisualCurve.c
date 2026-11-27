#include "types.h"

#pragma opt_propagation off
#pragma opt_strength_reduction off
typedef struct E { s32 *tab; u32 a; u32 b; u8 n; u8 pad[3]; } E;
extern void *Mem_AllocSigned(s32 a, s32 b);

s32 *MenuGraphics_ReadKeyedVisualCurve(s32 *src, E *e)
{
    s32 i;
    s32 j;
    s32 k;
    s32 v;
    s32 *q;
    u8 n = *(u8 *)src;
    src = (s32 *)((u8 *)src + 4);
    e->n = n;
    e->tab = Mem_AllocSigned(3, n * 8);
    i = 0;
    goto cond;
body:
    j = i * 2;
    e->tab[j] = src[0] >> 12;
    v = src[1];
    q = e->tab;
    k = j + 1;
    q[k] = v;
    src += 2;
    i++;
cond:
    if (i < e->n) goto body;
    return src;
}
