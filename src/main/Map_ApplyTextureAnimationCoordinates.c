#include "types.h"
typedef struct { s16 x, y; } Pt;
typedef struct { u16 n; u16 p2; Pt pt[1]; } A;
typedef struct { u8 p0[6]; s16 h6, h8; u8 pa[8]; s16 h12, h14; u8 p16[8]; s16 h1e, h20; u8 p22[8]; s16 h2a, h2c; u8 p2e[14]; } E;
typedef struct { u8 pad[8]; u16 n; u16 p; E e[1]; } M;
void Map_ApplyTextureAnimationCoordinates(A *a, u32 i, M *m)
{
    E *e;
    s32 dx, dy, xv;
    Pt *p, *q;
    if (a->n >= m->n) return;
    p = a->pt;
    q = p + i;
    e = &m->e[a->n];
    dx = e->h1e - e->h6;
    dy = e->h20 - e->h8;
#define X *(s16 *)((u8 *)p + i * 4)
    e->h6 = X;
    e->h8 = q->y;
    e->h12 = X;
    e->h14 = q->y + dy;
    xv = X; e->h1e = xv + dx;
    e->h20 = q->y + dy;
    xv = X; e->h2a = xv + dx;
    e->h2c = q->y;
}
