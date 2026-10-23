#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 pad[0x10];
} Cv;

typedef struct {
    Cv c[3];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 2;
    u8 b31;
    u8 b32;
} O;

typedef struct {
    s32 v[4];
} V4;

extern s32 func_ov000_01fff070(void *, s32, s32);
extern s32 func_ov000_01ffee74(void *, s32, s32);
extern s32 func_ov000_01ffef44(void *, s32, s32, s32);
extern s32 func_ov000_01ffeff4(void *, s32);
extern s32 func_ov000_01ffe3bc(s32);

V4 func_ov000_01fff130(O *o, s32 arg)
{
    V4 r;
    s32 a, b, k;

    if (o->f2 == 0) {
        r.v[0] = r.v[1] = r.v[2] = 0;
        return r;
    }
    if (o->f2 == 1) {
        r.v[0] = r.v[1] = r.v[2] = 0x1000;
        return r;
    }
    if (o->f0 != 0 || o->f1 != 0) {
        if (o->f0 != 0 && o->f1 != 0 && o->b31 == 0 && o->b32 == 0) {
            a = func_ov000_01fff070(o, arg, 0);
            b = func_ov000_01fff070(o, arg, 1);
            r.v[0] = r.v[1] = r.v[2] = func_ov000_01ffee74(o, a, b);
            goto done;
        }
        if (o->f0 != 0) {
            switch (o->b31) {
            case 0:
                r.v[0] = r.v[1] = r.v[2] = func_ov000_01fff070(o, arg, 0);
                break;
            case 1:
                r.v[0] = r.v[1] = func_ov000_01fff070(o, arg, 0);
                r.v[2] = func_ov000_01fff070(&o->c[2], arg, 0);
                break;
            case 2:
                r.v[0] = r.v[2] = func_ov000_01fff070(o, arg, 0);
                r.v[1] = func_ov000_01fff070(&o->c[1], arg, 0);
                break;
            case 3:
                r.v[1] = r.v[2] = func_ov000_01fff070(&o->c[1], arg, 0);
                r.v[0] = func_ov000_01fff070(o, arg, 0);
                break;
            }
        } else {
            r.v[0] = func_ov000_01fff070(o, arg, 0);
            r.v[1] = func_ov000_01fff070(&o->c[1], arg, 0);
            r.v[2] = func_ov000_01fff070(&o->c[2], arg, 0);
        }
        if (o->f1 != 0) {
            switch (o->b32) {
            case 0:
                a = func_ov000_01fff070(o, arg, 1);
                if (a == 0) arg = 0; else arg = func_ov000_01ffe3bc(a);
                r.v[0] = func_ov000_01ffef44(o, r.v[0], a, arg);
                r.v[1] = func_ov000_01ffef44(o, r.v[1], a, arg);
                r.v[2] = func_ov000_01ffef44(o, r.v[2], a, arg);
                break;
            case 1:
                a = func_ov000_01fff070(o, arg, 1);
                if (a == 0) k = 0; else k = func_ov000_01ffe3bc(a);
                r.v[0] = func_ov000_01ffef44(o, r.v[0], a, k);
                r.v[1] = func_ov000_01ffef44(o, r.v[1], a, k);
                a = func_ov000_01fff070(&o->c[2], arg, 1);
                if (a != 0) a = func_ov000_01ffe3bc(a);
                r.v[2] = func_ov000_01ffee74(&o->c[2], r.v[2], a);
                break;
            case 2:
                a = func_ov000_01fff070(o, arg, 1);
                if (a == 0) k = 0; else k = func_ov000_01ffe3bc(a);
                r.v[0] = func_ov000_01ffef44(o, r.v[0], a, k);
                r.v[2] = func_ov000_01ffef44(o, r.v[2], a, k);
                a = func_ov000_01fff070(&o->c[1], arg, 1);
                if (a != 0) a = func_ov000_01ffe3bc(a);
                r.v[1] = func_ov000_01ffee74(&o->c[1], r.v[1], a);
                break;
            case 3:
                a = func_ov000_01fff070(&o->c[1], arg, 1);
                if (a == 0) k = 0; else k = func_ov000_01ffe3bc(a);
                r.v[1] = func_ov000_01ffef44(&o->c[1], r.v[1], a, k);
                r.v[2] = func_ov000_01ffef44(&o->c[1], r.v[2], a, k);
                a = func_ov000_01fff070(o, arg, 1);
                if (a != 0) a = func_ov000_01ffe3bc(a);
                r.v[0] = func_ov000_01ffee74(o, r.v[0], a);
                break;
            }
        } else {
            r.v[0] = func_ov000_01ffee74(o, r.v[0], func_ov000_01fff070(o, arg, 1));
            r.v[1] = func_ov000_01ffee74(&o->c[1], r.v[1], func_ov000_01fff070(&o->c[1], arg, 1));
            r.v[2] = func_ov000_01ffee74(&o->c[2], r.v[2], func_ov000_01fff070(&o->c[2], arg, 1));
        }
    done:;
    } else {
        r.v[0] = func_ov000_01ffeff4(&o->c[0], arg);
        r.v[1] = func_ov000_01ffeff4(&o->c[1], arg);
        r.v[2] = func_ov000_01ffeff4(&o->c[2], arg);
    }
    return r;
}
