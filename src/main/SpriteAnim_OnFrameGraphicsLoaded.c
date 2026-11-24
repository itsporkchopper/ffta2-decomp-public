#include "types.h"

typedef struct P {
    struct P *next;
    u8 pad[0x3c - 4];
} P;

typedef struct {
    u8 pad[0x5fa4];
    P *fa4;
} G;

typedef struct {
    u32 w[0x11];
} Ent;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

void SpriteAnim_OnFrameGraphicsLoaded(u32 a, G *g)
{
    s32 o;
    P *p;
    u32 z;
    s32 j;
    p = g->fa4;
    z = 0;
    goto co;
bo:
    j = z;
    goto ci;
bi:
    o = j * 0x44;
    j++;
    if (a == *(u32 *)((u8 *)p + 0x3c + o)) *(u32 *)((u8 *)p + 0x3c + o) = z;
ci:
    if (j < *(s16 *)((u8 *)p + 0x140)) goto bi;
    p = p->next;
co:
    if (p != 0) goto bo;
}
