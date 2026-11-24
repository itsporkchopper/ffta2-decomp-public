#include "types.h"

typedef struct {
    u64 a, b, c;
    u16 d, s;
} Sv;

void CP_SaveContext(Sv *o)
{
    o->a = *(volatile u64 *)0x4000290;
    o->b = *(volatile u64 *)0x4000298;
    o->d = *(vu16 *)0x4000280 & 3;
    o->c = *(volatile u64 *)0x40002b8;
    o->s = *(vu16 *)0x40002b0 & 1;
}
