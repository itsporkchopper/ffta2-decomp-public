#include "types.h"
typedef struct N { struct N *next; u8 p[0x10]; float f14; float f18; u8 p2[0x14]; u8 f30; } N;
typedef struct M { struct M *next; u32 f4; u32 f8; u32 fc; u8 f10, f11; u16 f12; s16 f14; u8 f16; u8 p17; u16 f18, f1a, f1c; } M;
typedef struct { u8 p[0x6ac]; N *f6ac; M *f6b0; M *f6b4; } G;
extern M *BattleVisual_AcquireIndicatorQueueEntry(G *);
extern M *List_Append(M *, M *);
extern s32 abs(s32);
#pragma opt_propagation off
typedef struct { u16 a, b; } Pt;
void BattleVisual_EnqueueUnitIndicator(G *g, u16 *b, u32 c, u32 d, u8 s1, u8 s2)
{
    M *e;
    M *q;
    u32 n;
    N *p;
    s32 v;
    e = BattleVisual_AcquireIndicatorQueueEntry(g);
    *(Pt *)&e->f18 = *(Pt *)b;
    e->f1c = b[2];
    e->f11 = s1;
    e->f10 = d;
    e->f14 = n = 0;
    e->f12 = c;
    e->f16 = s2;
    e->fc = d;
    e->f8 = e->f8 + 1;
    if (d <= 1) {
        g->f6b0 = List_Append(g->f6b0, e);
        return;
    }
    p = g->f6ac;
    goto c1;
b1:
    if (p->f30 == s2) {
        if (p->f18 - p->f14 <= 0) v = 0;
        else v = abs((s32)(p->f18 / (p->f18 - p->f14)) >> 2);
        if (v > e->f14) e->f14 = v;
    }
    p = p->next;
c1:
    if (p != 0) goto b1;
    q = g->f6b4;
    goto c2;
b2:
    if (q->f16 == s2) {
        if ((s32)q->fc >= 2) n++;
    }
    q = q->next;
c2:
    if (q != 0) goto b2;
    if (n != 0) {
        s32 w = n * 16 + (n - 1) * 8;
        if (e->f14 < w) e->f14 = w;
    }
    g->f6b4 = List_Append(g->f6b4, e);
}
