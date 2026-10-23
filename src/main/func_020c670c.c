#include "types.h"
typedef struct Ent {
    struct Ent *next; u8 pad4[0xc]; u32 f10; u32 pad14; u32 f18; u32 f1c; u32 f20;
    u16 f24; s16 f26; s16 f28; s16 f2a; s16 f2c; s16 f2e; u8 pad30[0x18];
} Ent;
typedef struct { Ent *head; s16 f4; s16 cnt; Ent ent[1]; } L;
typedef struct Nd { struct Nd *next; u8 pad[0xc]; u16 f10; } Nd;
typedef struct { Nd *head; } H;
typedef struct { u32 f0; u8 f4; u8 f5; u8 p6[4]; u16 fa; } A;
typedef struct {
    u32 f0; u32 f4; u32 f8; u16 fc; u16 fe; u8 f10; u8 f11; u8 f12; u8 f13; u32 f14;
    u32 a : 1; u32 b : 1; u32 c : 1; u32 d : 1; u32 e : 1; u32 pad : 4; u32 f : 1;
} T;

extern L *func_020ca0dc(A *a);
extern H *func_020c9ef4(A *a);
extern s32 func_020c6328(u32 a, H *h);
extern Ent *func_020415ec(Ent *h, Ent *e);
extern s32 func_020635d0(u32 o, u32 n);
extern s32 func_020670c8(u32 o);
extern s32 func_020670e4(u32 o);
extern u32 *func_020bca88(void);
extern u32 func_020b4e18(u32 o, u32 n);
extern u32 func_020b5424(u32 o, u32 n);
extern u32 func_02062228(u32 e, u32 o);
extern u32 func_0201eb88(u32 a);
extern u32 func_0205d8d0(u32 o);
extern Ent *func_020ca0f8(L *l, u32 id, u32 o);
extern s32 func_0204164c(Ent *h, Ent *e);
extern Ent *func_020415d8(Ent *h, Ent *e);
extern void func_02009594(void *p, u32 v, u32 n);
extern u32 func_020672ec(void);
extern u32 func_02070acc(void *buf, T *t);
extern u32 func_02070784(void *buf, u32 n, u32 f);
extern s32 func_020c66d8(void *buf, u32 n);
extern s32 func_02067138(u32 o);
extern u16 func_02070630(void *buf, u32 n);
extern void func_020c6374(A *a, Ent *e, u32 r);
extern void func_020c63ec(A *a, Ent *e, u32 r, void *buf, u32 n);
extern s32 func_02045748(u32 id);
extern void func_020c629c(Ent *e, void *buf, u32 n);
extern void func_020706b8(void *buf, u32 n, s16 *x, s16 *y);
extern void func_020c6660(A *a, Ent *e, u32 r, u32 f);
extern s32 func_02011d18(s32 v);
extern u32 _u32_div_f(u32 a, u32 b);
extern s32 func_02046f5c(u32 id);
extern void func_02070564(void *buf, u32 n, s16 *x, s16 *y);
extern s32 func_02046ec4(u32 id);
extern s32 func_020ca254(A *a, u32 o, u32 x, u32 y, u32 id);
extern u32 func_020c7c4c(A *a);
extern s32 func_02046e88(u32 id);
extern s16 func_020416a4(Ent *h);
extern s32 func_02070a7c(u32 v);
extern void func_02067100(u32 o, u32 v);

static inline BOOL fl(u32 o, u32 n) { return (func_020b4e18(o, n) & 1) != 0; }
#pragma opt_loop_invariants off
s16 func_020c670c(A *a, u32 b, u32 c, u32 d, u32 e)
{
    L *l;
    H *h;
    s32 m;
    s32 fx;
    s32 k;
    u32 o;
    u32 r9;
    u32 r4;
    Nd *nd;
    Ent *en;
    u32 buf[0x2c];
    T t;
    u32 r7;
    u32 x44;
    u32 x48;
    u32 c5;
    u32 c4;
    u32 a0;
    u32 id;
    u32 v4c;
    s32 w;
    s32 t1;
    s32 sv;
    s32 rv;
    s32 sb;

    l = func_020ca0dc(a);
    h = func_020c9ef4(a);
    m = func_020c6328(a->f0, h);
    while (l->head != 0) l->head = func_020415ec(l->head, l->head);
    if (func_020635d0(a->f0, 0x1d) != 0 || func_020635d0(a->f0, 0xa) != 0) fx = 0; else fx = 1;
    if (fx != 0) {
        fx = func_020670c8(a->f0);
        if (func_020670e4(a->f0) != 0) fx = 0;
    }
    for (k = 0; k < 0x12; k++) {
        if (func_020bca88()[k] == 0) continue;
        if (func_020b4e18(func_020bca88()[k], 8) & 0x20) continue;
        o = func_020bca88()[k];
        r4 = 0;
        r9 = func_02062228(e, o);
        if (c != 0) r9 ^= 1;
        if (d != 0) {
            r9 = (func_0201eb88(0) % 100 > 0x32) ? 1 : 0;
        }
        if ((b & 2) && r9 != 0) r4 = 1;
        if (b & 1) { if (r9 == 0) r4 = 1; }
        if (b & 0x10) { if (func_020b4e18(o, 8) & 4) r4 = 0; }
        if (b & 0x20) { if (func_0205d8d0(a->f0) != o) r4 = 0; }
        if (r4 == 0) continue;
        for (nd = h->head; nd != 0; nd = nd->next) {
            en = func_020ca0f8(l, nd->f10, o);
            if (en != 0) {
                if (!(en->f20 & 8)) {
                    if (func_0204164c(l->head, en) == 0) {
                        if (en->f18 != 0) l->head = func_020415d8(l->head, en);
                    }
                }
                continue;
            }
            en = &l->ent[l->cnt];
            func_02009594(en, 0, 0x48);
            func_02009594(&t, 0, 0x1c);
            x44 = func_020b5424(o, 0x2f);
            x48 = func_020b5424(o, 0x2e);
            c5 = a->f5;
            c4 = a->f4;
            a0 = a->f0;
            id = nd->f10;
            v4c = func_020672ec();
            func_02009594(&t, 0, 0x1c);
            t.f0 = v4c;
            t.f4 = a0;
            t.f10 = c4;
            t.a = 1;
            t.f12 = x48;
            t.b = 0;
            t.f13 = x44;
            t.c = 0;
            t.d = 0;
            t.e = 0;
            t.f11 = c5;
            t.f8 = o;
            t.fc = id;
            t.f = 1;
            t.fe = id;
            t.f14 = 0x1000;
            r7 = func_02070acc(buf, &t);
            en->f10 = o;
            en->f24 = nd->f10;
            en->f20 = (r9 != 0) ? 1 : 0;
            if (r7 == 0) {
                en->f20 |= 0x208;
                en->f18 = 0;
                l->cnt++;
                continue;
            }
            en->f1c = func_02070784(buf, r7, 1);
            sv = func_020c66d8(buf, r7);
            if (fx == 0) {
                en->f18 = en->f1c;
            } else {
                en->f18 = func_02070784(buf, r7, !(func_02067138(o) != 0 && r9 != 0));
            }
            en->f26 = func_02070630(buf, r7);
            if (en->f26 == 0) {
                if (func_02067138(o) != 0) en->f20 |= 0x100;
            }
            if (fx != 0 || r9 == 0) {
                func_020c6374(a, en, r9);
                func_020c63ec(a, en, r9, buf, r7);
            }
            if (func_02045748(en->f24) == 0 && en->f18 == 0) en->f20 |= 0x100;
            if (en->f18 != 0 || func_02045748(en->f24) != 0) {
                func_020c629c(en, buf, r7);
                func_020706b8(buf, r7, &en->f28, &en->f2a);
                func_020c6660(a, en, r9, fx);
                rv = en->f28;
                if (rv < 0) {
                    sb = func_020b4e18(o, 0x1d);
                    w = sb + func_02011d18(rv);
                    if (w < 0) {
                        w = 0;
                    } else {
                        if ((u32)w > func_020b4e18(o, 0x1e)) w = func_020b4e18(o, 0x1e);
                    }
                    en->f28 = -(w - func_020b4e18(o, 0x1d));
                    if (en->f28 < 0) {
                        en->f28 >>= 1;
                        if (en->f28 == 0) en->f28 = -1;
                    }
                    t1 = _u32_div_f(100 * func_020b4e18(o, 0x1d), func_020b4e18(o, 0x1e));
                    if (t1 > 0x37 && !(en->f18 & 0x80)) en->f20 |= 0x100;
                } else {
                    sb = func_02011d18(rv);
                    t1 = func_020b4e18(o, 0x1d) - (sb + sb / 2);
                    if (t1 <= 0) en->f20 |= 0x80;
                }
                rv = en->f2a;
                if (rv < 0) {
                    if (en->f10 == a->f0) {
                        if (t1 < 0) t1 = 0;
                        else if (t1 > m) t1 = m;
                        en->f2a = -(t1 - m);
                    } else {
                        sb = func_020b4e18(o, 0x1f);
                        w = sb + func_02011d18(rv);
                        if (w < 0) {
                            w = 0;
                        } else {
                            if ((u32)w > func_020b4e18(o, 0x20)) w = func_020b4e18(o, 0x20);
                        }
                        en->f2a = -(w - m);
                    }
                    if (en->f2a < 0) {
                        en->f2a >>= 1;
                        if (en->f2a == 0) en->f2a = -1;
                    }
                }
                if (en->f2a > 0) {
                    if (func_020b4e18(o, 0x1f) == 0) en->f2a = 0;
                }
                if (en->f28 == 0 && en->f2a == 0) {
                    if (!(en->f18 & 0xd0)) {
                        if (en->f18 & 0x300) en->f18 &= ~0x307;
                    }
                }
                if (en->f26 == 0) {
                    if (sv != 0 || r9 == 0) en->f20 |= 0x100;
                }
                if (func_02046f5c(en->f24) != 0) {
                    en->f2c = -en->f28;
                } else {
                    func_02070564(buf, r7, &en->f2c, &en->f2e);
                }
                if (en->f2c > 0) {
                    if ((s32)func_020b4e18(o, 0x1d) <= en->f2c) en->f20 |= 8;
                }
                if (a->f0 != o && func_02046ec4(en->f24) != 0) {
                    u32 xx = func_020b5424(o, 0x2e);
                    u32 yy = func_020b5424(o, 0x2f);
                    if (func_020ca254(a, o, (u8)xx, (u8)yy, en->f24) == 0) en->f20 |= 0x40;
                }
                l->head = func_020415d8(l->head, en);
            }
            l->cnt++;
        }
    }
    if (func_020c7c4c(a) & 0x40) {
        Ent *x;
        for (x = l->head; x != 0; x = x->next) {
            Ent *f;
            s32 i;
            if (x->f20 & 4) continue;
            if (func_02046e88(x->f24) == 0) continue;
            f = 0;
            for (i = 0; i < l->cnt; i++) {
                Ent *y = &l->ent[i];
                if (y->f24 == 0x31f && y->f10 == x->f10) f = y;
            }
            if (f != 0) {
                switch (x->f18 & 7) {
                case 1:
                    if ((f->f18 & 7) != 1) continue;
                    break;
                case 2:
                    if ((f->f18 & 7) != 2) continue;
                    break;
                default:
                    continue;
                }
            }
            x->f20 |= 4;
        }
    }
    l->f4 = func_020416a4(l->head);
    if ((*(u32 *)((u8 *)a + 0x11008) & 1) && !(a->fa & 0x10) && func_020670c8(a->f0) != 0) {
        func_02067100(a->f0, 1);
        if (l->cnt != 0) {
            for (k = 0; k < l->cnt; k++) {
                Ent *y = &l->ent[k];
                if (!(y->f20 & 8) && (y->f20 & 1)) {
                    if (func_02070a7c(y->f1c) == 0 && y->f1c == y->f18) {
                        func_02067100(a->f0, 0);
                        break;
                    }
                }
            }
        }
    }
    return l->f4;
}
