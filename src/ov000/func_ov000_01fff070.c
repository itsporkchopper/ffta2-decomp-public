#include "types.h"
#pragma opt_loop_invariants off

typedef struct { s32 x, y; } Pt;
typedef struct {
    Pt *p0;
    Pt *p4;
    u16 lim[2];
    u8 n[2];
} Curve;
extern s32 func_02002cc0(s32, s32);
extern s32 func_02002c84(s32, s32);

s32 func_ov000_01fff070(Curve *c, s32 x, s32 sel) {
    Pt *p;
    s32 px, py, i, cx, cy;
    s32 lim;
    if (sel == 0) p = c->p0; else p = c->p4;
    lim = c->lim[sel];
    if (lim != 0 && x > lim) {
        x = func_02002cc0(x, lim);
    }
    i = cy = 0;
    goto cond;
body:
    cx = p->x;
    cy = p->y;
    p++;
    if (cx == x) return cy;
    if (cx > x) {
        cx = cx - px;
        return py + func_02002c84((cy - py) * (x - px), cx);
    }
    px = cx;
    py = cy;
    i++;
cond:
    if (i < ((volatile Curve *)c)->n[sel]) goto body;
    return cy;
}
