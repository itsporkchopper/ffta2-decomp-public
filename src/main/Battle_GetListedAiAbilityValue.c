#include "types.h"
typedef struct { u8 p[0x10]; u16 h10; u16 h12; u8 p2[8]; } E;
typedef struct { u8 p[6]; s16 cnt; E e[1]; u8 pad[0x388 - 8 - 0x1c]; } G;
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

u32 Battle_GetListedAiAbilityValue(u8 *o, u32 id)
{
    G *g;
    u32 i;
    s32 j;
    G *gi;
    s32 z;
    E *q;
    z = i = 0;
    goto c1;
b1:
    g = (G *)(o + 0xf8 + 0xf800);
    gi = &g[i];
    j = z;
    goto c2;
b2:
    q = &gi->e[j];
    if (q->h10 == id) return q->h12;
    j++;
c2:
    if (j < ((volatile G *)gi)->cnt) goto b2;
    i++;
c1:
    if (i < 2) goto b1;
    return 0;
}
