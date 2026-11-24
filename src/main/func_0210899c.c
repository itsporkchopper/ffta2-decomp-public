#pragma opt_propagation off
#include "types.h"
typedef struct { u32 f0; u32 f4; } G8;
extern struct { u32 f0; u32 f4; G8 *f8; u32 fc; u32 f10; u32 f14; u32 f18; } data_02132410;
extern u8 data_0211e84c[];
typedef struct { u8 pad[0xc]; s16 hc; s16 he; u16 h10; u16 h12; } E;
typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } T;
typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    s16 h1e;
    u8 pad20[4];
    u8 f24[0x58];
    u8 f7c[0x144];
    u8 b1c0;
    s8 b1c1;
    u16 h1c2;
} O;
typedef struct { s32 a, b, c, d; } R;
extern T *func_020b1084(void *a, u32 b, s32 c, void *d);
extern void func_020b278c(void *o, s32 a, s32 b, u32 c, u32 d);
extern E *func_020b1888(void *a, s32 id);
extern void func_020b020c(void *a, u32 b, s32 c);
extern void *func_020a370c(void *a);
extern void func_020b0c04(void *a, void *b);
extern u32 func_020a51d4(void *a, u32 b);
extern void func_020b0b7c(void *a, u32 b);
extern void func_020b0b90(void *a, u32 b);
extern void func_020ca704(void *a);
extern void func_020ca730(void *a, R *r, s32 n);
extern void func_020afc78(void *a, s32 b, s32 c);
extern void func_020b25c8(void *o);
extern void func_020ca9bc(void *a);
extern void func_020caa18(void *a);
extern s32 func_0210ab28(u32 a);
extern s32 func_02106eec(u32 a);
extern s32 Stub_ReturnZero(void *o, s32 a);

s32 func_0210899c(O *o, s32 *m)
{
    switch (m[0]) {
    case 1: {
        T *t;
        u32 k;
        void *h;
        s32 x, y;
        E *a, *b;
        R r;
        s32 x0, y0, x1, y1;
        s32 ax, ay, aw, ah, bx, bw;
        k = data_02132410.f4;
        if (o == 0) {
            t = 0;
        } else {
            t = func_020b1084(o->f24, k, 0x19, o);
        }
        o->h1c2 = m[1];
        o->b1c1 = 1;
        func_020b278c(o, t->h4, t->h6, t->h8, t->ha);
        func_020b020c(func_020b1888(o->f24, 0x20), (u16)(o->h1c2 + 0x2af8), 0);
        h = func_020b1888(o->f24, 0x22);
        func_020b0c04(h, func_020a370c(data_0211e84c));
        func_020b0b7c(h, func_020a51d4(0, o->h1c2));
        func_020b0b90(h, m[2] & 0xff);
        func_020ca704(o->f7c);
        x = o->h1c;
        y = o->h1e;
        a = func_020b1888(o->f24, 0xd);
        b = func_020b1888(o->f24, 0x13);
        ax = a->hc;
        bx = b->hc;
        bw = b->h10;
        aw = bx + bw - ax;
        ah = a->h12;
        ay = a->he;
        x0 = x + ax;
        y0 = y + ay;
        x1 = x0 + aw;
        y1 = y0 + ah;
        r.a = x0;
        r.b = y0;
        r.c = x1;
        r.d = y1;
        func_020ca730(o->f7c, &r, 8);
        a = func_020b1888(o->f24, 0x1c);
        ax = a->hc;
        aw = a->h10;
        ah = a->h12;
        x0 = x + ax;
        ay = a->he;
        y0 = y + ay;
        x1 = x0 + aw;
        y1 = y0 + ah;
        r.a = x0;
        r.b = y0;
        r.c = x1;
        r.d = y1;
        func_020ca730(o->f7c, &r, 8);
        a = func_020b1888(o->f24, 0x1d);
        aw = a->h10;
        ah = a->h12;
        ax = a->hc;
        ay = a->he;
        x0 = x + ax;
        y0 = y + ay;
        x1 = x0 + aw;
        y1 = y0 + ah;
        r.a = x0;
        r.b = y0;
        r.c = x1;
        r.d = y1;
        func_020ca730(o->f7c, &r, 8);
        func_020afc78(func_020b1888(o->f24, 0x14), 0, 0);
        func_020afc78(func_020b1888(o->f24, 9), 0, 0);
        func_020afc78(func_020b1888(o->f24, 0xc), 0, 0);
        func_020b25c8(o);
        break;
    }
    case 5:
        func_020ca9bc(o->f7c);
        o->b1c0 = 1;
        break;
    case 8: {
        s32 v = 0;
        if (data_02132410.f8 != 0) {
            if (data_02132410.f8->f4 == 0) {
                v = func_0210ab28(o->h1c2);
            } else if (data_02132410.f8->f4 == 1) {
                v = func_02106eec(o->h1c2);
            } else if (data_02132410.f8->f4 == 2) {
                v = func_0210ab28(o->h1c2);
            }
        } else {
            v = func_02106eec(o->h1c2);
        }
        func_020afc78(func_020b1888(o->f24, 0x14), 0, v);
        func_020afc78(func_020b1888(o->f24, 9), 0, o->b1c1);
        func_020afc78(func_020b1888(o->f24, 0xc), 0, o->b1c1 * v);
        break;
    }
    case 4:
        func_020caa18(o->f7c);
        break;
    case 6:
        o->b1c0 = 2;
        break;
    case 2:
        data_02132410.f18 = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
