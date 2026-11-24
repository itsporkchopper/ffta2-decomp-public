#include "types.h"

typedef struct Obj {
    u8 pad0[0x7c];
    u16 f7c[6];
    u32 pad88;
    s32 h[6];
} Obj;

typedef struct Gl {
    u8 pad[0x14];
    Obj *f14;
} Gl;

typedef struct Arg {
    s32 f0;
    s32 f4;
    s32 f8;
} Arg;

extern Gl data_02131644;
extern s32 func_020deb14(Obj *o, void *m);

extern void func_020b27c4(Obj *o, s32 a);
extern s32 func_020b1cfc(s32 a, s32 b, void *f, Arg *g);
extern void func_020b278c(Obj *o, s32 a, s32 b, s32 c, s32 d);
extern void func_020b25c8(Obj *o);
extern void func_020b1fdc(s32 h);
extern s32 Stub_ReturnZero(Obj *o, s32 a);

s32 func_020def9c(Obj *o, s32 *msg)
{
    Arg a;
    s32 i;

    switch (*msg) {
    case 1:
        data_02131644.f14 = o;
        func_020b27c4(o, 0x5a);
        a.f4 = 0;
        a.f8 = 9;
        o->h[0] = func_020b1cfc(0, 0x1d0, func_020deb14, &a);
        o->h[1] = func_020b1cfc(0, 0x1d0, func_020deb14, &a);
        a.f4 = 0;
        a.f8 = 0xb;
        o->h[2] = func_020b1cfc(0, 0x1d0, func_020deb14, &a);
        a.f4 = 1;
        a.f8 = 0xa;
        o->h[3] = func_020b1cfc(0, 0x1d0, func_020deb14, &a);
        o->h[4] = func_020b1cfc(0, 0x1d0, func_020deb14, &a);
        o->h[5] = func_020b1cfc(0, 0x1d0, func_020deb14, &a);
        o->f7c[0] = 0;
        o->f7c[1] = 0;
        o->f7c[2] = 0;
        o->f7c[3] = 0;
        o->f7c[4] = 0;
        o->f7c[5] = 0;
        func_020b278c(o, 0, 0, 0x100, 0xc0);
        func_020b25c8(o);
        break;
    case 2:
        i = 0;
        goto cond;
    body:
        func_020b1fdc(o->h[i]);
        o->h[i] = 0;
        i++;
    cond:
        if (i < 6) goto body;
        data_02131644.f14 = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
