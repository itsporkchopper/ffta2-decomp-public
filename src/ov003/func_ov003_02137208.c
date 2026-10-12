#include "types.h"

typedef struct Pt { s16 x; s16 y; } Pt;
typedef struct V { u32 pad; s32 x; s32 y; } V;
typedef struct D { u8 pad[8]; Pt pts[1]; } D;
typedef struct G { u8 pad0[0xd8]; D *d; u8 pad1[0x1c0 - 0xdc]; V *v; } G;
extern G *data_ov003_0213f0a0;
extern s8 data_ov003_0213ee2c[];
extern s32 func_020d0c50(s32 n);

void func_ov003_02137208(void)
{
    s32 i = data_ov003_0213ee2c[func_020d0c50(0x16)];
    G *g = data_ov003_0213f0a0;
    V *v = g->v;
    Pt *pts = g->d->pts;
    Pt *q;
    v->x = pts[i].x << 12;
    q = &pts[i];
    data_ov003_0213f0a0->v->y = q->y << 12;
}
