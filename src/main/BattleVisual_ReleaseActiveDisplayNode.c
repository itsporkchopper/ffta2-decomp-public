#include "types.h"
typedef struct Q { struct Q *next, *prev; s32 f8, fc, f10; u8 pad14[0x15]; u8 b29; u8 pad2a[2]; s32 f2c; } Q;
typedef struct { u8 p[0x6ac]; Q *f6ac; u8 p1[8]; Q *f6b8; } G;
extern void Mem_Free(s32);
extern Q *List_Remove(Q *, Q *);
extern Q *List_FindByKey(Q *, u32);
extern u32 Heap_FreeById(s32, s32 *);
void BattleVisual_ReleaseActiveDisplayNode(G *g, Q *q)
{
    Q *r;
    Mem_Free(q->f10);
    q->f10 = 0;
    if (q->fc >= 2 && g->f6b8 != 0) {
        r = List_FindByKey(g->f6b8, q->b29);
        if (r != 0) {
            r->f8 = r->f8 - 1;
            if (r->f8 <= 0) {
                g->f6b8 = List_Remove(g->f6b8, r);
                r->f8 = 0;
                Heap_FreeById(8, &r->f10);
            }
        }
    }
    g->f6ac = List_Remove(g->f6ac, q);
    if (q->f2c == -1) return;
    Heap_FreeById(9, &q->f2c);
}
