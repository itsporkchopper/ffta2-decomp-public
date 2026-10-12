#include "types.h"

typedef struct { s16 x, y; } P;
typedef struct { u16 a; s16 b; s32 x; s32 y; s32 z; } Q;
typedef struct { u8 pad[0xd8]; u8 *p; u8 pad2[0x1bc - 0xdc]; Q *q; } G;
extern G *data_ov003_0213f0a0;
extern const s8 data_ov003_0213ee2c[];

void func_ov003_02134bc0(u32 a, u32 idx)
{
    s32 zero = 0;
    G *g = data_ov003_0213f0a0;
    P *t = (P *)(g->p + 8);
    g = (G *)g->q;
    ((Q *)g)->b = zero;
    ((Q *)g)->x = t[data_ov003_0213ee2c[idx]].x << 12;
    ((Q *)g)->y = t[data_ov003_0213ee2c[idx]].y << 12;
    ((Q *)g)->z = zero;
}
