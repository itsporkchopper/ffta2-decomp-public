#include "types.h"

typedef struct W {
    s32 f0;
    s16 f4;
    s16 f6;
    u8 f8;
    u8 f9;
    s16 fa;
    s16 fc;
    u8 fe;
    u8 ff;
} W;

typedef struct T {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u16 h20;
    u8 pad22[0x74];
    s16 f96;
    u8 pad98[4];
    s16 f9c;
    s16 f9e;
    u8 pada0[2];
    s16 fa2;
    u8 pada4[2];
    s16 fa6;
    s16 fa8;
    s16 faa;
    u8 fac;
    u8 fad;
    s16 fae;
    s32 fb0;
    u8 padb4[0x10];
    s32 lo : 2;
    s32 mid : 5;
    s32 b7 : 1;
} T;

typedef struct S {
    u8 pad0[4];
    T *f4;
    u8 pad8[0x14];
    s16 f1c;
    s16 f1e;
    u8 pad20[0x24];
    void *f44;
} S;

extern void func_020b3208(S *s, T *t, void *p);
extern void func_02050890(W *w, s32 x);
extern void func_020508f0(W *w);
extern u32 UiList_GetVisibleRowCount(T *t);
extern s32 _s32_div_f(s32 a, s32 b);
extern s32 Stub_ReturnZero(S *s, s32 x);

s32 func_020b3490(S *s, s32 *msg)
{
    W w;
    T *t;
    s32 x;
    s32 m = *msg;
    if (m != 1) {
        if (m == 0xb) {
    t = s->f4;
    x = 0;
    func_020b3208(s, t, s->f44);
    if (t->b7 != 0 && t->faa != 0) {
        u32 v;
        s32 n;
        s32 nx;
        func_02050890(&w, x);
        w.fe = t->fac;
        w.ff = t->fad;
        w.f0 = -t->fb0;
        if (t->lo == 0) {
            x += t->h20 - 7;
        }
        x += t->fae;
        nx = -s->f1c;
        nx += x;
        w.f4 = nx;
        w.f6 = -s->f1e;
        w.fa = t->f9c;
        v = UiList_GetVisibleRowCount(t);
        w.f9 = v;
        w.f8 = t->f96 * (v & 0xff);
        if (t == 0) {
            n = 0;
        } else {
            n = t->f9e * t->fa6 + (t->fa8 + t->fa2);
        }
        w.fc = _s32_div_f(n, t->f9e);
        func_020508f0(&w);
    }
        } else {
            return Stub_ReturnZero(s, 0);
        }
    }
    return 0;
}
