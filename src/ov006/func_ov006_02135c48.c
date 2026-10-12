#include "types.h"

typedef struct M {
    s16 w;
    s16 h;
    s16 f4;
    u8 pad6[2];
    u8 a[0x10];
    u8 b[0x10];
    u8 d[1];
} M;

typedef struct G {
    u8 pad[0x108];
    M *f108;
} G;

extern G *data_ov006_02136200;

u8 func_ov006_02135c48(s32 x, s32 y)
{
    M *m = data_ov006_02136200->f108;
    s32 xx, yy;
    u8 *t;
    s32 v;
    if (x < 0) return 0;
    if (y < 0) return 0;
    if (x >= m->w * 2) return 0;
    if (y >= m->h * 2) return 0;
    yy = y / 2;
    xx = x / 2;
    if (m->f4 > xx) t = m->a; else t = m->b;
    v = m->d[(yy * m->w) / 2 + xx / 2];
    if (xx & 1) v = (u8)(v >> 4);
    return t[v & 0xf];
}
