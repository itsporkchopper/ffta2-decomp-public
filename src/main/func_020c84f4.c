#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct N { struct N *next; u8 p0[0xc]; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u16 f24; } N;
typedef struct { u32 f0; u16 h4; u16 pad; } E;
typedef struct { u32 f0; u8 f4, f5, f6, f7, f8, f9, pa, pb; } R;
typedef struct { u8 p0[4]; u8 b4, b5; u8 p1[0x74]; u16 h7a; u8 p2[0x2008 - 0x7c + 0x80]; } S;
extern N **func_020ca0dc(u32 s);
extern s32 func_02045748(u32 a);
extern u8 *func_020b4e18(u32 a, s32 b);
extern void func_020c9f0c(u8 *s);
extern u8 *func_020c9ef4(u8 *s);
extern void func_020c9f40(u8 *s);
extern void func_02009594(void *p, s32 v, s32 n);
extern u16 func_020c9e0c(u32 a, u8 *b, s32 c, s32 d, s32 e, u8 *f);
extern u32 func_020b5424(u32 id, u32 k);
extern s32 func_020c3f30(u8 *s, s32 a);
extern s32 func_020635d0(u32 a, s32 b);
extern s32 func_020c670c(u8 *s, s32 a, s32 b, s32 c, u32 d);
extern void func_020c7448(u8 *s, s32 a);
extern s32 func_020c82bc(u8 *s, s32 a, s32 b, s32 c, u16 *o, u8 *p, u8 *q);
extern s32 func_020c8240(u8 *s, s32 a, s32 b, s32 c, s32 d, u8 *e, u8 *f, u8 *g, u8 *h);
s32 func_020c84f4(u8 *self, s32 a, s32 b, s32 c, u16 *oa, u16 *ob, u8 *r9, u8 *r11, u8 *s4, u8 *s5)
{
    N *n;
    E *tab;
    struct { u16 hh; u8 pr[2]; R rec[12]; } L;
    s32 i;
    s32 s28;
    u32 fl;
    u8 *q;
    u32 so;
    R *r8;
    E *r6;
    *ob = 0;
    *oa = 0;
    *(u16 *)(self + 0x7a) = 0;
    n = *func_020ca0dc((u32)self);
    tab = (E *)(self + 0x2088);
    goto c1;
b1:
    if (func_02045748(n->f24) != 0) {
        i = *(u16 *)(self + 0x7a);
        *(u16 *)(self + 0x7a) = i + 1;
        tab[i].f0 = n->f10;
        tab[i].h4 = n->f24;
    }
    n = n->next;
c1:
    if (n != 0) goto b1;
    s28 = 0;
    L.pr[0] = self[4];
    L.pr[1] = self[5];
    i = 0;
    goto c2;
b2:
    r8 = &L.rec[i];
    r8->f9 = 0xff;
    r8->f8 = 0xff;
    r8->f0 = func_020c8240(self, tab[i].h4, tab[i].f0, b, c, r9 ? &r8->f4 : 0, r9 ? &r8->f6 : 0, L.pr, &r8->f8);
    i++;
c2:
    if (i < *(u16 *)(self + 0x7a)) goto b2;
    fl = *(u32 *)(self + 0x11008);
    if ((fl & 1) == 0) {
        if (r11 == 0) return 0;
        if ((fl & 2) == 0) return 0;
        i = 0;
        goto c3;
    b3:
        if (L.rec[i].f0 == 1 || L.rec[i].f0 == 3) {
            if (L.rec[i].f8 != 0xff) {
                r11[0] = L.rec[i].f8;
                r11[1] = L.rec[i].f9;
                return 3;
            }
        }
        i++;
    c3:
        if (i < *(u16 *)(self + 0x7a)) goto b3;
        return 0;
    }
    *(u32 *)(self + 0x11008) = 1;
    so = *(u32 *)self;
    q = func_020b4e18(so, 1);
    func_020c9f0c(self);
    i = 0;
    goto c4;
b4:
    r8 = &L.rec[i];
    r6 = &tab[i];
    func_020c9f40(func_020c9ef4(self));
    func_02009594(func_020ca0dc((u32)self), 0, 0x6c08);
    *(u16 *)(func_020c9ef4(self) + 6) = func_020c9e0c(tab[i].f0, func_020c9ef4(self) + 8, 0x20, 1, 0, (u8 *)&L.hh);
    *(u32 *)self = tab[i].f0;
    self[4] = func_020b5424(tab[i].f0, 0x2e);
    self[5] = func_020b5424(tab[i].f0, 0x2f);
    {
        s32 r = 0;
        switch (L.rec[i].f0) {
        case 1:
            q[8] = r8->f6;
            q[9] = r8->f7;
        case 2:
            if (func_020c3f30(self, 0) <= 0) goto nx;
            if (func_020c670c(self, 3, func_020635d0(so, 0x1e), func_020635d0(so, 0x1d), so) <= 0) goto nx;
            func_020c7448(self, 0);
            func_020c7448(self, a);
            r = func_020c82bc(self, b, c, (s32)s5, ob, s4, 0);
        }
        if (r != 2) goto nx;
    }
    s28 = r8->f0;
    if (s28 == 2) {
        r9[0] = r8->f4;
        r9[1] = r8->f5;
        *oa = r6->h4;
    }
    if (s28 == 1) {
        r9[0] = r8->f4;
        r9[1] = r8->f5;
        r11[0] = r8->f6;
        r11[1] = r8->f7;
        *oa = r6->h4;
    }
    if (s28 > 0) goto done;
nx:
    i++;
c4:
    if (i < *(u16 *)(self + 0x7a)) goto b4;
done:
    func_020c9f0c(self);
    q[8] = L.pr[0];
    q[9] = L.pr[1];
    *(u32 *)self = so;
    self[4] = L.pr[0];
    self[5] = L.pr[1];
    *(u32 *)(self + 0x11008) = fl;
    if (s28 == 0 && r11 != 0 && (*(u32 *)(self + 0x11008) & 2)) {
        i = 0;
        goto c5;
    b5:
        if (L.rec[i].f0 == 1 || L.rec[i].f0 == 3) {
            if (L.rec[i].f8 != 0xff) {
                r11[0] = L.rec[i].f8;
                r11[1] = L.rec[i].f9;
                return 3;
            }
        }
        i++;
    c5:
        if (i < *(u16 *)(self + 0x7a)) goto b5;
    }
    return s28;
}
