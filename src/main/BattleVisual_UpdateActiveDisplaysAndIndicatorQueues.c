#include "types.h"
typedef struct N { struct N *next; u8 p[0x10]; float f14; float f18; float f1c; } N;
typedef struct { u8 p[0x6ac]; N *f6ac; } G;
extern void BattleVisual_ReleaseActiveDisplayNode(G *, N *);
extern void BattleVisual_ProcessIndicatorQueues(G *);
void BattleVisual_UpdateActiveDisplaysAndIndicatorQueues(G *g)
{
    N *n = g->f6ac;
    goto cond;
body:
    if (n->f14 < n->f18) n->f14 = n->f14 + n->f1c;
    else BattleVisual_ReleaseActiveDisplayNode(g, n);
    n = n->next;
cond:
    if (n != 0) goto body;
    BattleVisual_ProcessIndicatorQueues(g);
}
