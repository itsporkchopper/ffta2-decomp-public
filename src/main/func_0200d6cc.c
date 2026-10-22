#include "types.h"

typedef struct { u32 a, b, c, d; } Q4;
typedef struct { u32 a, b; } Q2;
typedef struct {
    Q4 nd;
    Q2 sq;
    u16 dm;
    u16 sm;
} Ctx;

void func_0200d6cc(Ctx *c)
{
    c->nd = *(Q4 *)0x4000290;
    c->sq = *(Q2 *)0x40002b8;
    c->dm = *(vu16 *)0x4000280 & 3;
    c->sm = *(vu16 *)0x40002b0 & 1;
}
