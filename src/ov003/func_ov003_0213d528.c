#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"


typedef struct Self {
    u8 pad[0xc];
    void (*cb)(s32);
} Self;

typedef struct E8 {
    u8 b0, b1, b2, b3;
    u32 w4;
} E8;

typedef struct E18 {
    u8 pad[0x18];
} E18;

typedef struct E30 {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    u8 pad1c[3];
    u8 b1f;
    u8 pad20[0x10];
} E30;

typedef struct Obj {
    u8 pad[0x50];
    s32 f50;
} Obj;

typedef struct G {
    u8 pad0[0xdc];
    u8 *fdc;
    u8 pade0[0x106 - 0xe0];
    s16 h106, h108, h10a, h10c;
    u8 pad10e[0x13c - 0x10e];
    E8 *f13c;
    E18 *f140;
    u8 pad144[0x164 - 0x144];
    u8 *f164;
    u8 pad168[0x1bc - 0x168];
    Obj *f1bc;
    s32 f1c0;
    s32 f1c4;
    u8 pad1c8[0x2d8 - 0x1c8];
    s32 f2d8, f2dc;
    u8 pad2e0[0x8360 - 0x2e0];
    E30 *f8360;
    s32 f8364;
    u8 pad8368[0x8388 - 0x8368];
    s16 h8388;
    u8 pad838a[0x838c - 0x838a];
    s32 f838c;
    u8 pad8390;
    u8 b8391;
    u8 b8392;
} G;

extern G *data_ov003_0213f0a0;
extern s8 data_0213143e;
extern s8 data_0213143d;

extern void *func_020e89a0(void);
extern void func_020d0c78(s32, s32);
extern void func_ov003_02138fec(Self *);
extern s32 func_020d0c50(s32);
extern void func_ov003_021337f4(s32, s32);
extern void func_ov003_02138e10(s32);
extern void func_ov003_02139924(s32);
extern void func_ov003_021337b4(void);
extern void func_ov003_0213368c(void);
extern void func_ov003_021352f4(Self *, s32, void *, s32);
extern void func_ov003_02137538(s32, Self *);
extern s32 func_02091f4c(s32);
extern s32 func_02100c54(void);
extern void func_ov003_02133630(s32);
extern u32 func_ov003_0213d2dc(void);
extern void func_020cab04(Self *, s32);
extern void func_ov003_02139e78(Self *, s32, s32);
extern void func_ov003_0213b58c(Self *);
extern s32 func_ov003_021388c0(void);
extern u16 func_0201ead8(void);
extern u16 func_0201eac8(void);
extern u16 func_0201eae8(void);
extern u16 func_020ca450(void);
extern s32 func_ov003_0213d348(void);
extern s32 func_ov003_02136568(void);
extern void func_020ca4ac(void);
extern u16 func_ov003_0213d408(u32);
extern void func_ov003_02133824(Self *);
extern s32 func_ov003_0213be28(u32, u16, u16 *, s32, s32 *, s32);
extern void func_ov003_02132fc0(s32);
extern u32 func_ov003_0213a170(Self *, s32, s32);
extern u32 func_ov003_0213d2b0(E18 *);
extern void func_ov003_0213cf94(E8 *, Self *, s32);
extern void func_ov003_021344f0(Self *, s32, E18 *);
extern s32 func_ov003_0213cd84(u8 *, s32, s32, s32, s32);
extern u32 func_ov003_0213a300(Self *, u8 *, u8 *, s32, s32, s32);
extern void func_ov003_02133760(s32);
extern void func_ov003_02133740(s32);
extern void *func_020b1888(void *, s32);
extern void func_020b02dc(void *, s32, s32);
extern void func_020b039c(void *);
extern void func_ov003_02134eb0(Self *, s32);

void func_ov003_0213d528(Self *self0, s32 a1)
{
    s32 keys;
    s32 none;
    u16 keys2;
    s32 i;
    u16 fl;
    u16 k;
    E8 *e;
    u8 *hdr;
    u8 *bb;
    Self *self;
    s32 out;
    s32 res;
    s32 sv;
    s32 prev;
    s32 cur;
    E18 *base;
    s32 idx;
    s32 h;
    s32 t1;
    s32 n1;
    s8 *p3e;
    s8 *p3d;
    u16 *pfl;
    s32 *pout;
    s32 k6;
    s32 k10;

    self = self0;
    func_020e89a0();
    data_ov003_0213f0a0->f1bc->f50 = 0;
    func_020d0c78(0x14, 1);
    data_ov003_0213f0a0->h8388 = -1;
    data_ov003_0213f0a0->b8391 = 0;
    data_ov003_0213f0a0->b8392 = 0;
    func_ov003_02138fec(self);
    idx = func_020d0c50(0x15);
    func_ov003_021337f4(idx, 1);
    i = 1;
    for (;;) {
        e = &data_ov003_0213f0a0->f13c[i];
        if (e->b1 <= idx && idx <= e->b2) {
            base = &data_ov003_0213f0a0->f140[e->b1];
            idx -= e->b1;
            break;
        }
        i++;
    }
    t1 = (s32)data_ov003_0213f0a0->f8360;
    n1 = data_ov003_0213f0a0->f8364;
    i = 0;
    goto c1;
b1:
    {
        s32 off = i * 0x30;
        if (idx != *(s32 *)(bb + off) && *(s32 *)((u8 *)t1 + off + 0x14) == 9) {
            func_ov003_021337f4(*(s32 *)(bb + off), 1);
        }
    }
    i++;
c1:
    bb = (u8 *)t1 + 0x18;
    if (i < n1) goto b1;
    func_ov003_02138e10(1);
    func_ov003_02139924(idx);
    hdr = data_ov003_0213f0a0->fdc;
    func_ov003_021337b4();
    func_ov003_0213368c();
    data_ov003_0213f0a0->h106 = idx;
    data_ov003_0213f0a0->h10c = data_ov003_0213f0a0->h106;
    data_ov003_0213f0a0->h108 = data_ov003_0213f0a0->h106;
    data_ov003_0213f0a0->h10a = -1;
    func_ov003_021352f4(self, a1, hdr + 8, idx);
    func_ov003_02137538(data_ov003_0213f0a0->h108, self);
    i = func_02091f4c(0xc);
    if (func_02100c54() == 1 || i != 0) {
        func_ov003_02133630(0);
    }
    func_ov003_0213d2dc();
    if (a1 == 0 && data_0213143e == 0 && data_0213143d == 0) {
        func_020cab04(self, 0);
    }
    sv = data_ov003_0213f0a0->f1c0;
    data_ov003_0213f0a0->f1c0 = data_ov003_0213f0a0->f1c4;
    data_ov003_0213f0a0->f838c = 0;
    data_ov003_0213f0a0->f2dc = 1;
    data_ov003_0213f0a0->f2d8 = 0;
    self->cb(2);
    func_ov003_02139e78(self, 0xc, i);
    func_ov003_0213d2dc();
    self->cb(1);
    data_ov003_0213f0a0->f1bc->f50 = 1;
    p3e = &data_0213143e;
    p3d = &data_0213143d;
    pfl = &fl;
    pout = &out;
    k6 = 6;
    k10 = 10;
    cur = data_ov003_0213f0a0->f8364;
    keys = (s32)data_ov003_0213f0a0->f8360;
    i = 0;
    goto c2;
b2:
    ((E30 *)keys)->b1f = 1;
    keys += 0x30;
    i++;
c2:
    if (i < cur) goto b2;
    cur = -1;
    none = cur;
    prev = 1;
    data_ov003_0213f0a0->b8391 = prev;
    for (;;) {
        func_ov003_0213b58c(self);
        if (func_ov003_021388c0() != 0) {
            fl = 0;
            keys = 0;
            keys2 = 0;
            k = 0;
        } else {
            fl = func_0201ead8();
            keys = func_0201eac8();
            keys2 = func_0201eae8();
            k = func_020ca450();
        }
        if (keys == 0 && k != 0) {
            if (k & 4) {
                cur = func_ov003_0213d348();
            } else if (k & 2) {
                if (func_ov003_02136568() != 0) {
                    fl = 0x400;
                } else if (cur == data_ov003_0213f0a0->h106) {
                    fl = 1;
                    func_020ca4ac();
                }
            } else if (k & 1) {
                keys = func_ov003_0213d408(keys);
            }
        }
        if ((fl & 0x400) || *p3e > 0 || *p3d > 0) {
            func_ov003_02133824(self);
        }
        out = 0;
        res = func_ov003_0213be28(keys, keys2, pfl, e->b1, pout, idx);
        if (prev != out && (prev = out) != 0) {
            if (idx != cur) cur = none;
            func_ov003_02132fc0(k6);
        }
        if (res >= 0 && data_ov003_0213f0a0->h106 == idx && (fl & 1)) {
            data_ov003_0213f0a0->f1bc->f50 = 0;
            if (func_ov003_0213a170(self, idx, 1) & 1) {
                switch (func_ov003_0213d2dc()) { case 0: goto L_db18; }
                goto L_db28;
            }
            data_ov003_0213f0a0->f1bc->f50 = 1;
            keys = data_ov003_0213f0a0->f8360[idx].f14;
            if (keys == 9) {
                if ((keys = func_ov003_0213d2b0(&base[idx])) != 0) goto done;
            } else {
                switch (keys) {
                case 5: case 6: case 8: case 17: case 18: case 19: case 20:
                    func_ov003_0213cf94(e, self, 0);
                    func_ov003_021344f0(self, keys, &base[idx]);
                    break;
                case 10: case 11:
                    func_ov003_02132fc0(k10);
                    break;
                }
            }
        }
        func_ov003_0213cf94(e, self, 1);
        if (res >= 0 && (h = data_ov003_0213f0a0->h106, h != idx) && (fl & 1)) {
            if (func_ov003_0213cd84(hdr, idx, h, 1, e->b1) == 1) {
                func_ov003_02132fc0(1);
                data_ov003_0213f0a0->f1bc->f50 = 0;
                if (func_ov003_0213a300(self, hdr, hdr + 8, idx, data_ov003_0213f0a0->h106, e->b1) == 0) {
                L_db18:
                    data_ov003_0213f0a0->f1bc->f50 = 1;
                }
            L_db28:
                idx = data_ov003_0213f0a0->h106;
                data_ov003_0213f0a0->f2d8 = 1;
                data_ov003_0213f0a0->f2dc = 0;
                keys = data_ov003_0213f0a0->f8360[idx].f14;
                if (keys == 9) {
                    if ((keys = func_ov003_0213d2b0(&base[idx])) != 0) goto done;
                } else {
                    switch (keys) {
                    case 5: case 6: case 8: case 17: case 18: case 19: case 20:
                        func_ov003_0213cf94(e, self, 2);
                        func_ov003_021344f0(self, keys, &base[idx]);
                        break;
                    }
                }
            }
        }
        func_ov003_02138e10(1);
        self->cb(1);
    }
done:
    data_ov003_0213f0a0->f1bc->f50 = 0;
    data_ov003_0213f0a0->f1c0 = sv;
    data_ov003_0213f0a0->f2dc = 0;
    data_ov003_0213f0a0->f2d8 = 0;
    func_ov003_02133760(0);
    data_ov003_0213f0a0->b8392 = 0;
    data_ov003_0213f0a0->b8391 = 0;
    func_ov003_02133740(0);
    {
        void *p;
        p = func_020b1888(data_ov003_0213f0a0->f164 + 0x24, 0xb);
        func_020b02dc(p, 0, 0);
        func_020b039c(p);
        p = func_020b1888(data_ov003_0213f0a0->f164 + 0x24, 0xe);
        func_020b02dc(p, 0, 0);
        func_020b039c(p);
        p = func_020b1888(data_ov003_0213f0a0->f164 + 0x24, 0xf);
        func_020b02dc(p, 0, 0);
        func_020b039c(p);
        p = func_020b1888(data_ov003_0213f0a0->f164 + 0x24, 0x10);
        func_020b02dc(p, 0, 0);
        func_020b039c(p);
    }
    func_ov003_02132fc0(0x8002);
    func_020d0c78(0x14, 0);
    func_ov003_02134eb0(self, keys);
    data_ov003_0213f0a0->f1bc->f50 = 1;
}
