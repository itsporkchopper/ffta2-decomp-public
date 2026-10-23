#include "types.h"

typedef struct P {
    struct P *next;
    u8 pad[0x3c - 4];
} P;

typedef struct {
    u8 pad[0x5fa4];
    P *fa4;
} G;

#pragma opt_strength_reduction off
void func_0203e404(u32 a, G *g)
{
    P *p = g->fa4;
    s32 j;
    u8 *b;
    goto co;
bo:
    j = 0;
    b = (u8 *)p + 0x3c;
    goto ci;
bi:
    {
        u32 *q = (u32 *)(b + j * 0x44);
        j++;
        if (a == *q) *q = 0;
    }
ci:
    if (j < *(s16 *)((u8 *)p + 0x140)) goto bi;
    p = p->next;
co:
    if (p != 0) goto bo;
}
