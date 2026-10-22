#include "types.h"

typedef struct { u32 a, b, c, d; } Q4;
typedef struct { u32 a, b; } Q2;

void func_0200d6cc(Q4 *dst)
{
    Q2 *d2;
    u16 *d3;
    *dst++ = *(Q4 *)0x4000290;
    d2 = (Q2 *)dst;
    *d2++ = *(Q2 *)0x40002b8;
    d3 = (u16 *)d2;
    *d3++ = *(vu16 *)0x4000280 & 3;
    *d3 = *(vu16 *)0x40002b0 & 1;
}
