#include "types.h"
typedef struct N { struct N *next; u8 p[0x10]; float f14; float f18; u8 p2[0x14]; u8 f30; } N;
N *BattleVisual_FindActiveDisplayNodeByKey(N *n, u32 k)
{
    goto cond;
body:
    if (n->f30 == k && n->f14 < n->f18) return n;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
