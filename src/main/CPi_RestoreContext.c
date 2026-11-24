#include "types.h"

typedef struct { u32 a, b, c, d; } Q4;
typedef struct { u32 a, b; } Q2;

typedef struct {
    Q4 q;
    Q2 p;
    u16 d;
    u16 s;
} Sv;

void CPi_RestoreContext(Sv *o)
{
    *(Q4 *)0x4000290 = o->q;
    *(u16 *)0x4000280 = o->d;
    *(u16 *)0x40002b0 = o->s;
    *(Q2 *)0x40002b8 = o->p;
}
