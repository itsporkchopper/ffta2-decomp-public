#include "types.h"

typedef struct { void *next; u8 pad[0xc]; u32 f10; } N;
typedef struct { void *f0; N *f4; } L;

extern void func_0207d114(L *l, N *n);

void BattleVisual_ClearTrackedUnitEffects(L *l)
{
    N *n = l->f4;
    goto cond;
body:
    func_0207d114(l, l->f4);
    n = l->f4;
cond:
    if (n != 0) goto body;
}
