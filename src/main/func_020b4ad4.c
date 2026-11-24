#include "types.h"

typedef struct P {
    u8 pad[0x1c];
    s16 f1c;
    s16 f1e;
} P;

typedef struct I {
    u8 pad[0xc];
    s16 fc;
    s16 fe;
    u16 f10;
    u16 f12;
} I;

typedef struct W {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad1[0x5c];
    u8 *f7c;
    P *f80;
    u8 pad2[0x10];
    s16 f94;
    s16 f96;
    u8 pad3[0x08];
    s16 fa0;
    u8 pad4[0x08];
    s16 faa;
    u8 pad5[0x10];
    s16 fbc;
    u8 pad7[4];
    s32 b0 : 2;
    s32 b2 : 5;
    s32 b7 : 1;
    s32 rest : 24;
} W;

typedef struct Rc {
    s32 a, b, c, d;
} Rc;

extern I *UiElement_FindById(void *p, u32 id);
extern s32 UiList_GetVisibleRowCount(W *w);
extern s32 func_020b397c(W *w);
extern void HitRects_Add(void *dst, Rc *r, s32 n);

#pragma opt_lifetimes off
void func_020b4ad4(W *w, void *dst, u32 id, u8 flags)
{
    s32 yb;
    s32 n;
    s32 y;
    s32 col;
    s32 x;
    s32 cw;
    s32 row;
    s32 ybase;
    s32 ch;
    Rc r;
    I *p;

    x = w->f80->f1c + w->f1c;
    ybase = w->f80->f1e + w->f1e;
    if (id != 0xffff) {
        p = UiElement_FindById(w->f7c + 0x24, id);
        x += p->fc;
        ybase += p->fe;
        w->fbc = id;
        cw = p->f10;
        ch = p->f12;
    } else {
        cw = w->f94;
        if (w->b7 && w->faa != 0) {
            cw -= 8;
        }
        ch = w->f96;
    }
    n = 0;
    row = 0;
    goto ocond;
obody:
    y = w->f96 * row + ybase;
    yb = y + ch;
    col = 0;
    goto icond;
ibody:
    if (n >= w->fa0) {
        return;
    }
    r.a = w->f94 * col + x;
    r.b = y;
    r.d = yb;
    r.c = r.a + cw;
    HitRects_Add(dst, &r, flags);
    col++;
    n++;
icond:
    if (col < func_020b397c(w)) goto ibody;
    row++;
ocond:
    if (row < UiList_GetVisibleRowCount(w)) goto obody;
}
