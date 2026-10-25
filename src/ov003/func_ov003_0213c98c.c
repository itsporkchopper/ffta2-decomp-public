#include "types.h"
typedef struct { s16 w; s16 h; s16 th; s16 pad; u8 tabA[16]; u8 tabB[16]; u8 map[1]; } M;
typedef struct { u8 pad[0xd4]; M *m; } St;
extern St *data_ov003_0213f0a0;
u32 func_ov003_0213c98c(s32 x, s32 y) {
    M *m = data_ov003_0213f0a0->m;
    u8 *tab;
    s32 v, hx, hy;
    if (x < 0) return 0;
    if (y < 0) return 0;
    if (x >= m->w * 2) return 0;
    if (y >= m->h * 2) return 0;
    x = x / 2;
    tab = (m->th > x) ? m->tabA : m->tabB;
    y = y / 2;
    v = m->map[y * m->w / 2 + x / 2];
    if (x & 1) v = (u8)(v >> 4);
    return tab[v & 0xf];
}
