#include "types.h"

typedef struct Self {
    u8 pad[0xc];
    void (*cb)(s32);
} Self;

typedef struct H {
    u8 pad[0x10];
    s32 f10;
} H;

typedef struct R {
    s16 s0;
    s16 s2;
    s8 b4;
    u8 pad5;
    s16 s6;
    s32 w8;
    u8 padc[4];
    u8 d[1];
} R;

typedef struct Pt { s16 x, y; } Pt;
typedef struct D { u8 pad[8]; Pt pts[1]; } D;

typedef struct Loc {
    s16 a, b, c;
    s8 d, e;
} Loc;

typedef struct Obj {
    u8 pad0[2];
    s16 h2;
    s32 f4;
    s32 f8;
    u8 padc[4];
    s32 f10;
    u8 f14[0x44 - 0x14];
    s32 f44;
    s32 f48;
    u8 f4c[0x54 - 0x4c];
    s32 f54;
} Obj;

typedef struct G {
    u8 pad0[0xc0];
    s32 fc0, fc4, fc8, fcc, fd0, fd4;
    D *fd8;
    u8 paddc[0xe4 - 0xdc];
    s32 fe4, fe8, fec, ff0;
    u8 padf4[0xfc - 0xf4];
    u8 bfc, bfd, bfe, bff;
    s16 h100, h102;
    u8 pad104[0x110 - 0x104];
    u32 f110;
    u8 pad114[0x13c - 0x114];
    s32 f13c, f140, f144, f148, f14c, f150, f154, f158, f15c;
    u8 pad160[4];
    s32 f164, f168, f16c, f170, f174, f178, f17c, f180, f184, f188, f18c;
    s32 f190, f194, f198, f19c, f1a0, f1a4, f1a8, f1ac;
    u8 pad1b0[0x1bc - 0x1b0];
    Obj *f1bc;
    Obj *f1c0;
    u8 pad1c4[0x2d8 - 0x1c4];
    s32 f2d8, f2dc;
    u8 pad2e0[0x837c - 0x2e0];
    s16 h837c;
    u8 pad837e[0x8388 - 0x837e];
    s16 h8388;
    u8 pad838a[0x8393 - 0x838a];
    u8 b8393;
    s32 f8394;
    s32 f8398;
    u8 pad839c[0x8470 - 0x839c];
    s32 f8470;
    u8 pad8474[0x8880 - 0x8474];
    s16 h8880, h8882, h8884, h8886;
} G;

extern G *data_ov003_0213f0a0;
extern s32 data_0212f280;
extern s8 data_ov003_0213ee2c[];
extern u8 data_ov003_0213ee6c[], data_ov003_0213ee78[], data_ov003_0213ee84[], data_ov003_0213ee90[];
extern u8 data_ov003_0213ee9c[], data_ov003_0213eea8[], data_ov003_0213eeb4[], data_ov003_0213eec0[];
extern u8 data_ov003_0213eecc[], data_ov003_0213eed8[], data_ov003_0213eee4[], data_ov003_0213eef0[];
extern u8 data_ov003_0213eefc[], data_ov003_0213ef0c[], data_ov003_0213ef18[];
extern u8 data_ov003_0213ef20[], data_ov003_0213ef38[], data_ov003_0213ef4c[], data_ov003_0213ef60[];
extern u8 data_ov003_0213ef78[], data_ov003_0213ef94[], data_ov003_0213efac[], data_ov003_0213efc0[];
extern u8 data_ov003_0213efd8[], data_ov003_0213eff0[], data_ov003_0213f008[];

extern s32 func_02020014(void);
extern void func_02020070(s32);
extern void func_020210b4(s32);
extern void func_020a0e74(s32);
extern void func_020838e4(s32);
extern void func_02026454(void);
extern void *func_0201f134(s32, s32, s32, s32);
extern void func_02009594(void *, s32, s32);
extern s32 func_0201db30(s32, void *, s32, s32);
extern void func_02083fd0(void);
extern void func_020840a0(void);
extern void func_ov000_01ffb4f0(void);
extern void func_020a082c(void);
extern void func_020a0820(void);
extern void func_020a4c54(void);
extern void func_020a4c64(void);
extern void func_0208f96c(void);
extern void func_020912b8(s32);
extern s32 func_020a41dc(s32, void *, s32, s32);
extern s32 func_020a4850(void *, s32);
extern s32 func_020a3ef4(void);
extern s32 func_020d0c50(s32);
extern H *func_0201fe48(void *, s32);
extern s32 func_020918b4(void);
extern s32 func_0201fea0(H *);
extern void func_0201ffe8(H *);
extern u8 func_020a3828(s32, s32, s32);
extern s32 func_020a34f8(s32, s32);
extern s32 func_020a4120(void *, void *, void *, s32);
extern void func_0201f188(void *);
extern s32 func_020b1cfc(s32, s32, void *, s32);
extern void func_020b25c8(s32);
extern void func_020cad6c(s32, s32);
extern void func_020f655c(void);
extern s32 func_020cae38(void);
extern void func_020e0f28(void);
extern void func_020f535c(void);
extern s32 func_020cb1d4(s32);
extern s32 func_020cb20c(s32);
extern void func_ov003_02133740(s32);
extern void func_ov003_0213366c(s32);
extern Obj *func_ov003_02137158(void);
extern s32 func_020d0f00(s32, void *, void *);
extern void func_020d0f0c(s32, s32);
extern void func_ov003_02133630(s32);
extern u32 func_02100c70(void);
extern s32 func_02098ea4(s32);
extern s32 func_02042268(s32);
extern void func_ov003_02137208(void);
extern void func_ov003_02134bc0(s32, s32);
extern void func_0201ddf8(void *, void *);
extern void func_02042460(s32, s32);
extern void func_ov003_02136404(void);
extern void func_ov003_02136850(void);
extern void func_ov003_02136254(void);
extern void func_ov003_0213673c(void);
extern void func_ov003_02135b84(void);
extern void func_ov003_02135c48(void);
extern void func_ov003_02135d80(void);
extern void func_ov003_02135eb8(void);
extern void func_ov003_02135ff0(void);
extern void func_ov003_0213599c(void);
extern void func_ov003_02135888(void);
extern void func_ov003_021365d4(void);
extern void func_ov003_021372b8(void);

#define WAIT(c) for (;;) { if (c) break; self->cb(1); }

#pragma opt_propagation off
void func_ov003_02137820(Self *self)
{
    u8 *p;
    H *h0, *h1, *h2, *h4, *h3, *h5, *h6, *h7, *h8;
    s32 z0, z1, z2, z3;
    R *r;
    Obj *o;
    Loc l;

    WAIT(func_02020014());
    func_02020070(0x40000);
    func_020210b4(3);
    func_020a0e74(4);
    func_020838e4(4);
    func_02026454();
    data_ov003_0213f0a0 = func_0201f134(6, 0x8dc4, 3, 1);
    func_02009594(data_ov003_0213f0a0, 0, 0x8dc4);
    data_ov003_0213f0a0->h837c = -1;
    data_ov003_0213f0a0->h8388 = -1;
    data_ov003_0213f0a0->f8394 = -1;
    data_ov003_0213f0a0->b8393 = 0;
    data_ov003_0213f0a0->f8398 = -1;
    data_ov003_0213f0a0->f190 = func_0201db30(6, func_02083fd0, 0, 0xa8);
    data_ov003_0213f0a0->f194 = func_0201db30(6, func_020840a0, 0, 0xac);
    data_ov003_0213f0a0->f198 = func_0201db30(6, func_ov000_01ffb4f0, 0, 0xae);
    data_ov003_0213f0a0->f19c = func_0201db30(6, func_020a082c, 0, 0xaa);
    data_ov003_0213f0a0->f1a0 = func_0201db30(6, func_020a0820, 0, 0xa7);
    data_ov003_0213f0a0->f1a4 = func_0201db30(6, func_020a4c54, 0, 0xa6);
    data_ov003_0213f0a0->f1a8 = func_0201db30(6, func_020a4c64, 0, 0xa9);
    data_ov003_0213f0a0->f1ac = func_0201db30(6, func_0208f96c, 0, 0xab);
    func_020912b8(0x82);
    p = data_ov003_0213ee6c;
    func_020a41dc(0, p, 2, 0);
    p = data_ov003_0213ee78;
    func_020a41dc(0, p, 2, 0);
    p = data_ov003_0213ee84;
    func_020a41dc(0, p, 2, 0);
    p = data_ov003_0213ee90;
    func_020a41dc(0, p, 2, 0);
    p = data_ov003_0213ee9c;
    func_020a41dc(0, p, 2, 0);
    p = data_ov003_0213eea8;
    func_020a41dc(0, p, 2, 0);
    p = data_ov003_0213eeb4;
    func_020a41dc(0, p, 2, 0);
    p = data_ov003_0213eec0;
    func_020a41dc(0, p, 3, 0);
    data_ov003_0213f0a0->f184 = func_020a41dc(0, data_ov003_0213eecc, 1, 0);
    data_ov003_0213f0a0->f178 = func_020a41dc(0, data_ov003_0213eed8, 1, 0);
    data_ov003_0213f0a0->f17c = func_020a41dc(0, data_ov003_0213eee4, 2, 0);
    data_ov003_0213f0a0->f180 = func_020a41dc(0, data_ov003_0213eef0, 2, 0);
    data_ov003_0213f0a0->f188 = func_020a41dc(0, data_ov003_0213eefc, 2, 0);
    data_ov003_0213f0a0->f18c = func_020a4850(data_ov003_0213ef0c, 1);
    data_0212f280 = func_020a4850(data_ov003_0213ef18, 2);
    WAIT(func_020a3ef4());
    data_ov003_0213f0a0->h100 = func_020d0c50(0x16);
    data_ov003_0213f0a0->h102 = data_ov003_0213f0a0->h100;
    data_ov003_0213f0a0->f110 = 0x3f800000;
    data_ov003_0213f0a0->fec = 0;
    data_ov003_0213f0a0->ff0 = 0;
    h0 = func_0201fe48(data_ov003_0213ef20, 6);
    h1 = func_0201fe48(data_ov003_0213ef38, 6);
    h2 = func_0201fe48(data_ov003_0213ef4c, 6);
    h3 = func_0201fe48(data_ov003_0213ef60, 6);
    h4 = func_0201fe48(data_ov003_0213ef78, 6);
    h5 = func_0201fe48(data_ov003_0213ef94, 6);
    h6 = func_0201fe48(data_ov003_0213efac, 6);
    if (func_020918b4() != 0) {
        h7 = func_0201fe48(data_ov003_0213efc0, 6);
        if (data_ov003_0213f0a0->h100 == 9) {
            h8 = func_0201fe48(data_ov003_0213efd8, 6);
        } else {
            h8 = func_0201fe48(data_ov003_0213eff0, 6);
        }
    } else {
        h7 = 0;
        h8 = h7;
    }
    z0 = func_0201fea0(h0);
    z1 = func_0201fea0(h1);
    z2 = func_0201fea0(h2);
    z3 = func_0201fea0(h3);
    func_0201fea0(h4);
    data_ov003_0213f0a0->fc0 = h0->f10;
    data_ov003_0213f0a0->fc4 = h1->f10;
    data_ov003_0213f0a0->fc8 = h2->f10;
    data_ov003_0213f0a0->fcc = h3->f10;
    data_ov003_0213f0a0->fd0 = h4->f10;
    data_ov003_0213f0a0->fd4 = h5->f10;
    data_ov003_0213f0a0->fd8 = (D *)h6->f10;
    if (h7 == 0) {
        r = 0;
        data_ov003_0213f0a0->fe4 = (s32)r;
    } else {
        data_ov003_0213f0a0->fe4 = h7->f10;
        r = (R *)h8->f10;
    }
    WAIT(func_02020014());
    func_0201ffe8(h0);
    func_0201ffe8(h1);
    func_0201ffe8(h2);
    func_0201ffe8(h3);
    func_0201ffe8(h4);
    func_0201ffe8(h5);
    func_0201ffe8(h6);
    if (h7 != 0) {
        func_0201ffe8(h7);
        func_0201ffe8(h8);
    }
    data_ov003_0213f0a0->bfc = func_020a3828(data_ov003_0213f0a0->f178, data_ov003_0213f0a0->fc0, z0);
    data_ov003_0213f0a0->bfd = func_020a3828(data_ov003_0213f0a0->f178, data_ov003_0213f0a0->fc4, z1);
    data_ov003_0213f0a0->bfe = func_020a3828(data_ov003_0213f0a0->f178, data_ov003_0213f0a0->fc8, z2);
    data_ov003_0213f0a0->bff = func_020a3828(data_ov003_0213f0a0->f184, data_ov003_0213f0a0->fcc, z3);
    for (;;) {
        if (func_020a34f8(data_ov003_0213f0a0->f178, 0) != 0 && func_020a34f8(data_ov003_0213f0a0->f184, 0) != 0) break;
        self->cb(1);
    }
    if (h7 != 0) {
        u8 *q;
        s32 off;
        l.a = 0;
        l.b = r->s0;
        l.c = r->s2;
        l.d = r->b4;
        l.e = 1;
        q = r->d;
        q += r->w8;
        data_ov003_0213f0a0->fe8 = func_020a4120(&l, r->d, data_ov003_0213f008, 1);
        func_020a3828(data_ov003_0213f0a0->fe8, (s32)q, r->s6);
        WAIT(func_020a3ef4());
        {
            s32 i;
            Pt *pts;
            s32 x;
            pts = data_ov003_0213f0a0->fd8->pts;
            i = data_ov003_0213ee2c[9];
            x = pts[i].x;
            pts = &pts[i];
            data_ov003_0213f0a0->h8880 = x - 4;
            data_ov003_0213f0a0->h8882 = pts->y - r->s2 + 4;
        }
        data_ov003_0213f0a0->h8884 = 0xc8;
        data_ov003_0213f0a0->h8886 = r->s2;
        func_0201f188(r);
        data_ov003_0213f0a0->f170 = func_020b1cfc(0, 0x7c, func_ov003_02136404, 0);
        func_020b25c8(data_ov003_0213f0a0->f170);
    }
    func_020cad6c(8, -1);
    func_020cad6c(9, -1);
    func_020cad6c(0xb, -1);
    func_020cad6c(0xa, -1);
    func_020f655c();
    WAIT(func_020cae38());
    func_020e0f28();
    func_020f535c();
    data_ov003_0213f0a0->f13c = func_020cb1d4(0);
    data_ov003_0213f0a0->f140 = func_020cb20c(0);
    data_ov003_0213f0a0->f144 = func_020b1cfc(0, 0x7c, func_ov003_02136850, 0);
    data_ov003_0213f0a0->f148 = func_020b1cfc(0, 0x7c, func_ov003_02136254, 0);
    data_ov003_0213f0a0->f16c = func_020b1cfc(0, 0x7c, func_ov003_0213673c, 0);
    data_ov003_0213f0a0->f14c = func_020b1cfc(0, 0x7c, func_ov003_02135b84, 0);
    data_ov003_0213f0a0->f150 = func_020b1cfc(0, 0x7c, func_ov003_02135c48, 0);
    data_ov003_0213f0a0->f154 = func_020b1cfc(0, 0x7c, func_ov003_02135d80, 0);
    data_ov003_0213f0a0->f158 = func_020b1cfc(0, 0x7c, func_ov003_02135eb8, 0);
    data_ov003_0213f0a0->f15c = func_020b1cfc(0, 0x7c, func_ov003_02135ff0, 0);
    data_ov003_0213f0a0->f164 = func_020b1cfc(0, 0x7c, func_ov003_0213599c, 0);
    data_ov003_0213f0a0->f168 = func_020b1cfc(0, 0x7c, func_ov003_02135888, 0);
    data_ov003_0213f0a0->f174 = func_020b1cfc(0, 0x1c0, func_ov003_021365d4, 0);
    func_020b25c8(data_ov003_0213f0a0->f144);
    func_020b25c8(data_ov003_0213f0a0->f148);
    func_020b25c8(data_ov003_0213f0a0->f14c);
    func_020b25c8(data_ov003_0213f0a0->f150);
    func_020b25c8(data_ov003_0213f0a0->f154);
    func_020b25c8(data_ov003_0213f0a0->f158);
    func_020b25c8(data_ov003_0213f0a0->f15c);
    func_020b25c8(data_ov003_0213f0a0->f164);
    func_020b25c8(data_ov003_0213f0a0->f168);
    func_020b25c8(data_ov003_0213f0a0->f16c);
    func_020b25c8(data_ov003_0213f0a0->f174);
    func_ov003_02133740(0);
    func_ov003_0213366c(0);
    o = func_ov003_02137158();
    data_ov003_0213f0a0->f1bc = o;
    o->f44 = 0x1000;
    o->h2 = 0;
    o->f4 = 0;
    o->f8 = 0;
    o->f48 = 0x15bf0;
    o->f10 = func_020d0f00(4, o->f14, o->f4c);
    func_020d0f0c(o->f10, 1);
    o = func_ov003_02137158();
    data_ov003_0213f0a0->f1c0 = o;
    o->f44 = 0x1000;
    o->h2 = 0;
    o->f4 = 0;
    o->f8 = 0;
    if (h7 != 0) {
        o->f48 = 0x15bf0;
        o->f10 = func_020d0f00(0x10, o->f14, o->f4c);
        func_020d0f0c(o->f10, 1);
        if (data_ov003_0213f0a0->h100 == 9) o->f54 = -1; else o->f54 = 1;
        func_ov003_02133630(0);
    } else {
        o->f48 = 0x3adf8;
        o->f10 = func_020d0f00(1, o->f14, o->f4c);
        func_020d0f0c(o->f10, 1);
        data_ov003_0213f0a0->f2d8 = 1;
        data_ov003_0213f0a0->f2dc = data_ov003_0213f0a0->f2d8;
        func_020d0f0c(o->f10, data_ov003_0213f0a0->f2d8);
    }
    if ((func_02100c70() & 1) == 0) {
        data_ov003_0213f0a0->f8470 = func_02098ea4(0x26);
        WAIT(func_02042268(data_ov003_0213f0a0->f8470));
    }
    func_ov003_02137208();
    {
        s32 a = func_020d0c50(0x16);
        func_ov003_02134bc0(a, func_020d0c50(0x16));
    }
    func_0201ddf8(self, func_ov003_021372b8);
    self->cb(2);
    if (data_ov003_0213f0a0->f8470 != 0) {
        func_02042460(data_ov003_0213f0a0->f8470, 0);
    }
    WAIT(func_02020014());
    func_02020070(0x800);
}
