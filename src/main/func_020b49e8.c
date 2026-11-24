#include "types.h"

typedef struct P {
    u8 pad[0x1c];
    s16 f1c;
    s16 f1e;
} P;

typedef struct W {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u16 f20;
    u8 pad1[0x5e];
    P *f80;
    u8 pad2[0x12];
    s16 f96;
    u8 pad3[0x12];
    s16 faa;
    s16 fac;
    s16 fae;
    u8 pad4[0x14];
    s32 b0 : 2;
    s32 b2 : 5;
    s32 b7 : 1;
    s32 rest : 24;
} W;

typedef struct Rc {
    s32 a, b, c, d;
} Rc;

extern s32 UiList_GetVisibleRowCount(W *w);
extern void HitRects_Add(void *dst, Rc *r, s32 n);

void func_020b49e8(W *w, void *dst)
{
    Rc r;
    s32 x, y, y2;

    if (!w->b7 || w->faa == 0) {
        return;
    }
    y2 = w->f96 * UiList_GetVisibleRowCount(w);
    x = w->f80->f1c + w->f1c - 2;
    y = w->f80->f1e + w->f1e - 2;
    if (w->b0 == 0) {
        x += w->f20 - 7;
    }
    x += w->fae;
    r.a = x;
    r.c = x + 0xc;
    r.b = y + 0xa;
    y2 = y + y2 - 6;
    r.d = y2;
    HitRects_Add(dst, &r, 2);
    r.b = y;
    r.d = y + 0xa;
    HitRects_Add(dst, &r, 2);
    r.b = y2;
    r.d = y2 + 0xa;
    HitRects_Add(dst, &r, 2);
}
