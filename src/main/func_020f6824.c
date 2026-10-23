#include "types.h"
typedef struct { u16 a, b, c, d; } Q;
typedef struct { u8 b0; u8 pad1; Q q[2]; } E;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[7];
    u8 f84;
    u8 f85;
    u16 f86;
    u8 f88;
    u8 f89;
    Q q[2];
} O;
extern E data_0211b248[];
#pragma opt_strength_reduction off
void func_020f6824(O *o, s32 idx)
{
    s32 i;
    E *e;
    Q *sq;
    Q *d;
    if (o->state != 0) return;
    e = &data_0211b248[idx];
    o->f84 = idx;
    o->f89 = e->b0;
    sq = e->q;
    i = 0;
    d = o->q;
    goto cond;
body:
    d[i].a = sq[i].a;
    d[i].b = sq[i].b;
    d[i].c = sq[i].c;
    d[i].d = sq[i].d;
    i++;
cond:
    if (i < o->f89) goto body;
    o->f85 = 0;
    o->f86 = 0;
    o->f88 = 0;
}
