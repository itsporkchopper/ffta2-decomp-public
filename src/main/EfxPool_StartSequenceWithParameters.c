#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u32 idx : 6; u32 mid : 22; u32 f : 4; } H;
typedef struct S {
    u8 pad0[0x10];
    u8 b10[0x1df];
    u8 n1ef;
    u8 pad1f0[0x2c];
    u8 b21c, b21d;
    u8 pad21e[0xa];
    u32 f228;
} S;
typedef struct N {
    u32 w0, w4;
    S *w8;
    u32 pad[2];
    u16 h14;
    u8 b16, b17;
    struct N *next, *prev;
    u32 pad2[2];
} N;
typedef struct { N t[16]; N *first, *last, *free; } G;
typedef struct {
    u32 h;
    u8 b4, b5, b6, b7;
    u8 flag : 1;
    u8 rem : 7;
} M;
extern G gEfxPoolEntryAndLoadStatePrefix;
extern void EfxCommand_ArmNextMultiTargetSignalOverride(u8);
extern BOOL EfxPool_StartSequence(u32, s32);
static inline N *find(u32 w)
{
    N *n;
    H *h = (H *)&w;
    if (h->idx >= 16) n = 0;
    else {
        n = &gEfxPoolEntryAndLoadStatePrefix.t[h->idx];
        if (n->w0 != w) n = 0;
    }
    return n;
}
BOOL EfxPool_StartSequenceWithParameters(M *m)
{
    N *n;
    S *p;
    s32 i;
    u8 old, next;
    n = find(m->h);
    if (n == 0) return 0;
    p = n->w8;
    if (p == 0) return 0;
    if (m->flag == 1) {
        p->f228 &= ~0x100;
        old = p->b10[0];
        p->b10[0] = m->b5;
        next = p->b10[1];
        i = 1;
        goto cond;
    body:
        if (m->b5 == p->b10[i]) {
            p->b10[i] = old;
            if (i == p->n1ef - 1) next = 0;
            else next = p->b10[i + 1];
            goto done;
        }
        i++;
    cond:
        if (i < p->n1ef) goto body;
    done:
        EfxCommand_ArmNextMultiTargetSignalOverride(next);
    } else {
        p->f228 |= 0x100;
    }
    p->b21c = m->b6;
    p->b21d = m->b7;
    return EfxPool_StartSequence(m->h, m->b4);
}
