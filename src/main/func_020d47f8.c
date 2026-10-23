#include "types.h"

typedef struct { s16 x0, y0, x1, y1, sx, sy, dx, dy, err, half, cnt; } L;
typedef struct { u8 id; u8 p1; s16 h2; s16 h4, h6, h8, ha; } Ec;
typedef struct { u32 flags; s16 h4, h6, h8, ha; L l0; L l1; } Er;
typedef struct { u8 t; u8 b1; s16 h2; s16 h4, h6; u8 pad[0x20]; Er *p28; } Cmd;

extern void func_0201ec58(L *);
extern u32 func_0201ecf0(L *);
extern void func_0201ebc8(L *, s32, s32, s32, s32);
extern Ec *func_020d3dac(void *s, u32 id);

void func_020d47f8(void *s, Cmd *c)
{
    Er *r = c->p28;
    s32 f = 0;
    Ec *e;

    func_0201ec58(&r->l0);
    func_0201ec58(&r->l1);
    if (func_0201ecf0(&r->l0) != 0) {
        f = 1;
    }
    c->h4 = r->l0.x0;
    c->h6 = r->l1.x0;
    e = func_020d3dac(s, c->b1);
    if (e == 0) {
        return;
    }
    if (r->h4 > 0) {
        if (c->h4 > e->h8) {
            f = 1;
            c->h4 = e->h4;
        }
    } else if (r->h4 < 0) {
        if (c->h4 < e->h4) {
            c->h4 = e->h8;
            f = 1;
        }
    }
    if (r->h6 > 0) {
        if (c->h6 > e->ha) {
            f = 1;
            c->h6 = e->h6;
        }
    } else if (r->h6 < 0) {
        if (c->h6 < e->h6) {
            c->h6 = e->ha;
            f = 1;
        }
    }
    if (f == 0) {
        return;
    }
    func_0201ebc8(&r->l0, c->h4, 0, (s16)(c->h4 + r->h4), r->h8);
    func_0201ebc8(&r->l1, c->h6, 0, (s16)(c->h6 + r->h6), r->h8);
}
