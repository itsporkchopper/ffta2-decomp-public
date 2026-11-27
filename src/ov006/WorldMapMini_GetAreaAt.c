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

extern G *gWorldMapMiniRuntimeState;

u8 WorldMapMini_GetAreaAt(s32 x, s32 y)
{
    M *m = gWorldMapMiniRuntimeState->f108;
    u8 *t;
    s32 v;
    if (x < 0) return 0;
    if (y < 0) return 0;
    if (x >= m->w * 2) return 0;
    if (y >= m->h * 2) return 0;
    x /= 2;
    y /= 2;
    if (m->f4 > x) t = m->a; else t = m->b;
    v = m->d[(y * m->w) / 2 + x / 2];
    if (x & 1) v = (u8)(v >> 4);
    return t[v & 0xf];
}
