#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    u16 fc;
    u16 fe;
    u8 f10, f11, f12, f13;
    s32 f14;
    u32 a : 1;
    u32 b : 1;
    u32 c : 1;
    u32 d : 1;
    u32 e : 1;
} P;
typedef struct { u32 pad : 10; u32 b10 : 1; u32 pad2 : 1; u32 b12 : 1; } F28;
typedef struct { u32 f0; s32 f4; s32 f8; u8 pad[0x1c]; F28 f28; } E;
typedef struct { u8 pad[8]; u8 f8; u8 f9; } Q;
extern void func_0206e018(s32 o, u8 *x, u8 *y);
extern Q *func_020b4e18(s32 o, s32 k);
extern s32 func_0205d828(void *a, s32 b);
extern s32 func_020b5424(s32 o, s32 k);
extern void func_020709c0(void *g, s32 o, s32 b, s32 c, s32 d, u16 e);
extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_02070acc(void *buf, void *p);
void func_02072ffc(u8 *pg, u16 k, s32 obj, s32 pobj2, u16 *p5, u16 *p6, u8 p7, u8 p8, s32 p9, E *buf, s32 cnt)
{
    u8 coords[4];
    u8 *volatile g;
    P m;
    s32 obj2;
    u8 s18;
    u8 t24;
    u8 s14;
    s32 sz;
    s32 i;
    u8 t25;
    E *e;
    s32 n;
    s32 acc;
    u8 t26;
    u8 t27;
    Q *q;
    P m2;
    s32 found;
    g = pg;
    obj2 = pobj2;
    *p6 = 0;
    *p5 = 0;
    if (k == 0x15f) {
        *p6 = 0x2710;
        *p5 = 0xff;
        return;
    }
    func_0206e018(obj, &coords[3], &coords[2]);
    q = func_020b4e18(obj, 1);
    if (func_0205d828(g + 0x1b8 + 0x9c00, obj2) != 0) {
        func_0206e018(obj2, &coords[1], &coords[0]);
    } else {
        coords[1] = p7;
        coords[0] = p8;
    }
    s18 = func_020b5424(obj, 0x2e);
    s14 = func_020b5424(obj, 0x2f);
    q->f8 = coords[3];
    q->f9 = coords[2];
    func_020709c0(g, obj, p9, 0, 0, k);
    sz = (s32)((u32)cnt * 0x2cu);
    func_02009594(buf, 0, sz);
    t25 = coords[1];
    t24 = coords[0];
    t26 = coords[2];
    t27 = coords[3];
    func_02009594(&m, 0, 0x1c);
    m.f0 = g;
    m.f4 = (void *)obj;
    m.f8 = (void *)obj2;
    m.fc = k;
    m.fe = k;
    m.f10 = t27;
    m.f11 = t26;
    m.f12 = t25;
    m.f13 = t24;
    m.f14 = 0x1000;
    m.a = 1;
    m.b = (p9 == 0);
    m.c = 0;
    m.d = 0;
    m.e = 0;
    n = func_02070acc(buf, &m);
    *p5 = 0;
    i = 0;
    goto c1;
b1: if (*(s32 *)((u8 *)buf + (i * 0x2c + 4)) > *(s16 *)p5) *p5 = *(s32 *)((u8 *)buf + i * 0x2c + 4);
    i++;
c1: if (i < n) goto b1;
    acc = 0;
    found = 0;
    *p6 = 0;
    i = 0;
    goto c2;
b2: e = (E *)((u8 *)buf + i * 0x2c);
    if (e->f28.b10) found = 1;
    acc |= *(u32 *)((u8 *)buf + i * 0x2c);
    if (*(u32 *)((u8 *)buf + i * 0x2c) & 0xc) {
        if (*(s16 *)p6 == 0) *p6 = e->f8;
        if (e->f28.b12) { s16 old = *(s16 *)p6; s16 neg = -1; *p6 = old * neg; }
        goto d2;
    }
    i++;
c2: if (i < n) goto b2;
d2:
    if ((acc & 0xc) == 0) *p6 = 0x2711;
    i = 0;
    goto c3;
b3: if (*(u32 *)((u8 *)buf + i * 0x2c) & 0x100) {
        *p6 = 0x2710;
        *p5 = 0xff;
    }
    i++;
c3: if (i < n) goto b3;
    q->f8 = s18;
    q->f9 = s14;
    func_020709c0(g, obj, p9, 0, 0, k);
    func_02009594(buf, 0, sz);
    t24 = coords[0];
    t25 = coords[1];
    t26 = coords[2];
    t27 = coords[3];
    func_02009594(&m2, 0, 0x1c);
    m2.f0 = g;
    m2.f4 = (void *)obj;
    m2.f8 = (void *)obj2;
    m2.fc = k;
    m2.fe = k;
    m2.f10 = t27;
    m2.f11 = t26;
    m2.f12 = t25;
    m2.f13 = t24;
    m2.f14 = 0x1000;
    m2.a = 1;
    m2.b = 0;
    m2.c = 0;
    m2.d = 0;
    m2.e = 0;
    n = func_02070acc(buf, &m2);
    i = 0;
    goto c4;
b4: buf[i].f28.b10 = found;
    i++;
c4: if (i < n) goto b4;
}
