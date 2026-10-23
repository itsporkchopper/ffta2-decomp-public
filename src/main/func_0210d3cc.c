#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u32 w[11]; } E;

extern void func_02009594(void *p, s32 a, s32 n);
extern s32 func_0210d568(void *p, s32 n);

void func_0210d3cc(u8 *p)
{
    s32 k;
    s32 i;
    s32 z;
    s32 j;
    u8 *q;
    q = p;
    func_02009594(p, 0, 0x1b8);
    i = z = 0;
    goto co;
bo:
    j = z;
    goto ci;
bi:
    ((E *)p)[j + 1].w[0] = 0x12345678;
    j++;
ci:
    if (j < 4) goto bi;
    i++;
    p += 0xdc;
co:
    if (i < 2) goto bo;
    i = 0;
    p = q;
    k = z;
    goto co2;
b2:
    *(u32 *)p = k;
    *(s32 *)p = func_0210d568(p, 0xdc);
    p += 0xdc;
    i++;
co2:
    if (i < 2) goto b2;
}
