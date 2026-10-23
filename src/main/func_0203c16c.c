#include "types.h"
typedef struct { u16 a, b; } E;
typedef struct { u8 pad[0xc]; s16 n; } H;
extern E *func_0203c160(H *);
u32 func_0203c16c(H *h)
{
    E *p;
    s32 i;
    u32 sum;
    s32 n;
    p = func_0203c160(h);
    n = h->n;
    i = 0;
    sum = n * 4;
    goto cond;
body:
    sum += (*(u32 *)((u8 *)p + p[i].b) - 1) * 8 + 0x10;
    i++;
cond:
    if (i < n) goto body;
    return sum;
}
