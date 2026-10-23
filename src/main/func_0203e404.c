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

void func_0203e404(u32 a, G *g)
{
    P *p;
    s32 j;
    u32 z;
    p = g->fa4;
    z = 0;
    goto co;
bo:
    j = z;
    goto ci;
bi:
    if (a == *(u32 *)((u8 *)p + 0x3c + j * 0x44)) *(u32 *)((u8 *)p + 0x3c + j * 0x44) = z;
    j++;
ci:
    if (j < *(s16 *)((u8 *)p + 0x140)) goto bi;
    p = p->next;
co:
    if (p != 0) goto bo;
}
