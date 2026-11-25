#include "types.h"

typedef struct N { struct N *next; u8 pad[0xc]; u32 f10; } N;
typedef struct { void *f0; N *f4; } L;

extern s32 func_0207d16c(u32 a);

s32 BattleVisual_AreTrackedUnitEffectsFinishedOrAbsent(L *l)
{
    N *n = l->f4;
    goto cond;
body:
    if (func_0207d16c(n->f10) == 0) return 0;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 1;
}
