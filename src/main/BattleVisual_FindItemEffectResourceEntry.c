#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u32 a; u16 b; u16 c; u32 d; } E;
typedef struct { s32 n; E e[1]; } L;

void *BattleVisual_FindItemEffectResourceEntry(u32 id, L *l)
{
    s32 i = 0;
    goto cond;
body:
    if (id == l->e[i].b) return &l->e[i];
    i++;
cond:
    if (i < ((volatile L *)l)->n) goto body;
    return 0;
}
