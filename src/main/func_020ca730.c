#include "types.h"
typedef struct { s32 x0, y0, x1, y1; } Q;
typedef struct { s32 x0, y0, x1, y1, fl; } R;
typedef struct { R r[16]; s16 n; u8 p[2]; u8 on; } W;
void func_020ca730(W *w, Q *q, u32 fl)
{
    s16 i = w->n;
    R *e;
    if (i >= 16) return;
    e = &w->r[i];
    *(Q *)e = *q;
    e->fl = fl;
    if (e->x0 < 0) e->x0 = 0;
    if (e->x1 > 0x100) e->x1 = 0x100;
    if (e->y0 < 0) e->y0 = 0;
    if (e->y1 > 0xc0) e->y1 = 0xc0;
    w->n++;
}
