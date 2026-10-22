#include "types.h"

typedef struct { u64 a, b; } P;
typedef struct {
    P nd;
    u64 s;
    u16 dm;
    u16 sm;
} Ctx;

void func_0200d6cc(Ctx *c)
{
    c->nd = *(P *)0x4000290;
    c->s = *(u64 *)0x40002b8;
    c->dm = *(vu16 *)0x4000280 & 3;
    c->sm = *(vu16 *)0x40002b0 & 1;
}
