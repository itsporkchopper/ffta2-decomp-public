#include "types.h"

typedef volatile u64 vu64;
typedef struct {
    u64 n, d, s;
    u16 dm;
    u16 sm;
} Ctx;

void func_0200d70c(Ctx *c)
{
    *(vu64 *)0x4000290 = c->n;
    *(vu64 *)0x4000298 = c->d;
    *(vu16 *)0x4000280 = c->dm;
    *(vu16 *)0x40002b0 = c->sm;
    *(vu64 *)0x40002b8 = c->s;
}
