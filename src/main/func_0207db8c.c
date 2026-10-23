#include "types.h"

typedef struct { u8 pad[4]; u16 h4; u8 pad6[4]; u16 h0a; u8 pad2[0x2c]; } It;
typedef struct {
    u8 pad[0x10]; u32 f10; u32 f14; u16 h18; u8 b1a : 4; u8 b1a_4 : 1; u8 b1a_r : 3; u8 b1b : 4; u8 b1b_4 : 2; u8 b1b_6 : 1; u8 b1b_7 : 1;
    u8 pad2[0x44];
    It it[1];
} E;
typedef struct {
    u8 pad[0x2c]; u16 h2c; u8 pad2[5]; u8 b34; u8 pad3[3]; u32 f38;
} F;
typedef struct {
    u8 pad[8]; u8 *f08; F *f0c; u32 f10; u32 f14; u32 f18; u8 pad2[4]; u16 h20; s8 b22; s8 b23; s16 h24; u8 pad3[2]; u32 f28;
} O;
typedef struct { u8 pad[0x16]; u8 pad16a : 4; u8 f16_4 : 1; } R;
typedef struct { u8 pad[8]; u16 h8; u16 ha; } V;

extern u32 func_020b58a8(u32 v);
extern void func_02009594(void *p, u32 v, u32 n);
extern E *func_0207d428(F *f, u32 id, s32 n);
extern E *func_0207b9a8(F *f);
extern u32 func_0207c0b4(F *f);
extern R *func_020cb14c(u32 v);
extern u32 func_020b4e18(u32 a, u32 b);
extern void func_0207d1ac(O *o, u32 id);
extern s32 func_0207dac8(void *it, s32 n);
extern void func_0207d910(u32 a, void *b, u32 c);
extern s32 func_0207d8b0(u32 a, u32 b, u32 c, void *d, u32 e, void *f, u32 g, u32 h);
extern s32 func_02046fd8(u32 v);
extern void func_0206e4c4(u32 a, u32 b, u32 c);
extern void func_0206ee28(u32 a, u32 b);
extern void func_0207d6ec(O *o, u32 a, u32 b, void *it);
extern V *func_0207c150(u32 a, u8 *b);
extern void func_020a2b0c(u32 v);
extern void func_0206e334(u32 id);
extern void func_0206e20c(u32 id);
extern void func_0206e248(u32 id, u32 a, u32 b);
extern void func_0206e7a8(u32 id, s32 a, s32 b);
extern u32 *func_020427b8(u32 n);
extern void func_0206e814(u32 id, s32 a, s32 b, void *fn, void *arg);
extern void func_0207db24();
extern void func_0206ca10(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern void func_0206e100(u32 id);
extern void func_0207d55c(O *o, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_0206e6ac(u32 id, u32 a, u32 b, u32 c, u32 d);
extern s32 func_0207da14(E *e);
extern void func_0206e668(u32 id);
extern s32 func_0207da88(E *e);
extern void func_02021c9c(u32 v);
extern void func_0206deec(u32 a, s16 *b);
extern void func_0206ddd4(s32 a, s32 b, u32 c);

s32 func_0207db8c(O *o, u32 id, u32 a, u32 b) {
    struct {
        s32 flag18;
        It *it1c;
        E *e;
        u32 s24, s28;
        R *s2c;
        s32 s30, k;
        s16 xy[2];
        u32 padxy;
        struct { u32 p0; u32 p1; } buf;
        s32 arr[2];
    } w;
    s32 ret = -1;
    s32 r5;
    u32 h;
    u32 r7;
    It *it;
    u32 r9;
    u32 r11;

    if (id == 0) goto tail;
    h = func_020b58a8(id);
    func_02009594(&w.buf, 0, 8);
    o->h24 = o->h24 + 1;
    w.e = func_0207d428(o->f0c, h, b);
    r7 = 0;
    if (w.e == 0) {
        if (!(o->f0c->h2c & 8)) return -1;
        w.e = func_0207b9a8(o->f0c);
        r7 = 1;
    }
    r11 = func_0207c0b4(o->f0c);
    if (o->f0c->f38 == w.e->f10) o->f28 |= 0x10;
    if (!(w.e->b1a > o->b22)) goto after;
    w.s2c = func_020cb14c(r11);
    if (o->f0c->f38 != 0) w.s28 = func_020b4e18(o->f0c->f38, 2) & 0xff;
    w.s24 = func_020b4e18(h, 2) & 0xff;
    it = &w.e->it[o->b22];
    if (w.e->b1a - 1 >= o->b22) w.flag18 = 0; else w.flag18 = 1;
    r9 = it->h0a;
    w.it1c = it;
    switch (r9 < 0xff) { case 0: w.flag18 = 0; }
    if (w.e->b1b_6) {
        func_0207d1ac(o, h);
        w.s30 = 1;
        w.arr[0] = 1;
        w.k = 0;
        goto kcond;
    }
    {
        s32 rv = func_0207dac8(it, 1);
        w.k = 0;
        w.s30 = 1;
        if (rv != 0 && rv == 1) {
            w.arr[0] = 1;
            w.arr[1] = w.k;
        } else {
            w.arr[0] = 0;
            w.arr[1] = 1;
        }
    }
    goto kcond;
kbody:
    if (w.arr[w.k] == 0) {
        r5 = 0;
        goto c0;
    b0:
        if (!((o->f28 << 23) >> 31)) func_0207d910(h, it, o->f0c->f38);
        if (func_0207d8b0(o->f14, h, o->f0c->f38, it, 0, &w.buf, o->f18, r9) != 0) r9 = 0xff;
        if (it->h4 & 0x4000) {
            if (r7 == 0 || func_02046fd8(r11) != 0) {
                if (!((o->f28 << 22) >> 31)) {
                    if (!(func_020b4e18(h, 8) & 0x400)) func_0206e4c4(h, 0x10, 1);
                }
            }
        }
        if (it->h4 & 0x2000) func_0206ee28(h, 3);
        if (it->h4 & 0x4002) {
            if (r7 == 0) func_0207d6ec(o, w.s28, w.s24, it);
            ret = 0x12;
        } else if (it->h4 & 0x80) {
            V *v = func_0207c150(o->h20, o->f08 + 0xc);
            if (v != 0 && w.s2c->f16_4) func_020a2b0c(v->ha);
            ret = 0x20;
        } else if (it->h4 & 4) {
            ret = 0x50;
        }
        r5++;
        it++;
    c0:
        if (r5 < 1) goto b0;
        func_0206e334(h);
        if (w.buf.p1 != 0) func_0206e20c(h);
        if (w.buf.p0 != 0) func_0206e248(h, 0x4f, 0x18);
    } else if (w.arr[w.k] == 1) {
        if (w.it1c->h4 & 0x400) {
            u8 *t = (u8 *)w.e + 0x100;
            if (*(s16 *)(t + 0x4e) > 0) {
                u32 *q = func_020427b8(0xc);
                q[0] = (u32)o;
                q[1] = (u32)w.e + 0x140;
                q[2] = (u32)w.e;
                func_0206e814(h, *(s8 *)(t + 0x74), *(s8 *)(t + 0x75), func_0207db24, q);
                w.flag18 = 0;
            } else {
                func_0206e7a8(h, *(s8 *)(t + 0x74), *(s8 *)(t + 0x75));
            }
        } else {
            func_0206ca10(o->f0c->f38, h, w.e->f14, w.e->b1b, r9, r7, 0);
            if ((r9 < 0xff) && r7 != 0) o->f28 |= 0x10;
        }
    }
    w.k++;
kcond:
    if (w.k <= w.s30) goto kbody;
    {
        u32 over = it >= &w.e->it[w.e->b1a];
        if (w.e->f14 != 0) {
            if (over || w.e->b1b_6) {
                func_0206e100(h);
                func_0207d55c(o, o->f0c->f38, w.e->f14, h, 0, o->f0c->b34);
            }
        }
    }
    if (w.flag18 != 0) {
        if (w.e->h18 < 0xff) {
            func_0206e100(h);
            func_0206e6ac(h, w.e->h18, 0xff, 2, 1);
        } else {
            func_0206e100(h);
        }
    }
    o->b23 = o->b23 + 1;
after:
    if (r11 < 0x289 || r11 > 0x289 + 0xc) ret = -1;
tail:
    if (a != 0) {
        u32 h2 = func_020b58a8(a);
        E *e2 = func_0207d428(o->f0c, h2, b + 1);
        if (e2 == 0) return -1;
        if (func_0207da14(e2) == 0) {
            if (e2->it[0].h0a < 0xff) func_0206e668(h2);
        }
        if ((o->f28 << 24) >> 31) {
            if (e2->f14 != 0) {
                F *f = o->f0c;
                func_0207d55c(o, f->f38, e2->f14, h2, 1, f->b34);
            }
            if (func_0207da88(e2) != 0) func_02021c9c(func_020b4e18(e2->f10, 2) & 0xff);
            if (o->b22 == 0) {
                if (e2->b1a_4) {
                    func_0206deec(o->f0c->f38, w.xy);
                    func_0206ddd4(w.xy[0] - 0x80, w.xy[1] - 0x78, 0x10);
                }
            }
        }
    }
    return ret;
}
