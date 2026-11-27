#include "types.h"

typedef struct Q { struct Q *next; u8 p0[0xc]; void *f10; void *f14; u8 p1[0x0c]; void *f24; } Q;
typedef struct {
    u8 pad[0x3dc0]; Q *l0, *l4, *l8, *lc; u8 p1[8]; void *(*fd8)(void *); void *(*fdc)(void *);
} G;
typedef struct P2 { u8 p0[0x10]; u8 *f10; u8 p1[4]; struct P2 *f18; u16 f1c; } P2;
typedef struct { P2 *f0; u8 *f4; u8 *f8; u8 p0[8]; void *f14; u8 p1[0x18]; s8 f30; s8 f31; s16 f32; s16 f34; u8 p2[0x44 - 0x36]; } E;
typedef struct R { struct R *next; u8 p0[0x2c]; E e[4]; u8 p1[0x140 - 0x30 - 4 * 0x44]; s16 f140; } R;
typedef struct { u8 pad[0x5fa0]; G *g; R *list; } S;

extern void MI_CpuCopy8(void *a, void *b, void *c);
extern void Mem_Free(void *p);
extern void Mem_AllocateAndFreeLargestHeap6Block(void);
extern void *List_FindByKey(void *a, u32 b);

#pragma opt_strength_reduction off
#define LOOPA(head, fld) \
    s = a; \
    q = s->g->head; \
    goto c##head##fld; \
b##head##fld: \
    f = q->fld; \
    if (q->f10 != 0) { \
        v = s->g->fdc(f); \
        MI_CpuCopy8(q->f10, v, f); \
        Mem_Free(q->f10); \
        q->f10 = v; \
    } \
    q = q->next; \
c##head##fld: \
    if (q != 0) goto b##head##fld;

#define LOOPB(head, fld) \
    s = a; \
    q = s->g->head; \
    goto d##head##fld; \
e##head##fld: \
    f = q->fld; \
    if (q->f10 != 0) { \
        v = s->g->fd8(f); \
        if (v == 0) goto n##head##fld; \
        MI_CpuCopy8(q->f10, v, f); \
        Mem_Free(q->f10); \
        q->f10 = v; \
    } \
n##head##fld: \
    q = q->next; \
d##head##fld: \
    if (q != 0) goto e##head##fld;

void SpriteAnim_CompactResourceBuffers(S *a)
{
    Q *q;
    void *f;
    S *s;
    void *v;
    R *r;
    s32 i;
    E *x;

    LOOPA(lc, f14)
    LOOPA(l8, f14)
    LOOPA(l0, f24)
    LOOPA(l4, f14)
    Mem_AllocateAndFreeLargestHeap6Block();
    LOOPB(l4, f14)
    LOOPB(l0, f24)
    LOOPB(lc, f14)
    LOOPB(l8, f14)
    r = a->list;
    goto oc;
ob:
    i = 0;
    goto ic;
ib:
    {
            u32 k;
            u8 *q2;
            s32 w;
            u32 idx;
            x = &r->e[i];
            idx = (x->f32 < x->f34) ? x->f31 : x->f30;
            q2 = x->f0->f10;
            w = *(s16 *)q2;
            if ((s32)idx >= w) {
                idx = (u16)(w - 1);
            }
            x->f8 = q2 + 4 + idx * 16;
            k = x->f8[7];
            x->f4 = x->f0->f18->f10 + *(u16 *)(x->f0->f18->f10 + k * 8);
            if (x->f14 != 0) {
                u8 *t = List_FindByKey(a->g->l4, k | ((u32)x->f0->f1c << 16));
                if (t != 0 && *(void **)(t + 0x10) != 0) {
                    x->f14 = *(void **)(t + 0x10);
                }
            }
        }
    i++;
ic:
    if (i < r->f140) goto ib;
    r = r->next;
oc:
    if (r != 0) goto ob;
}
