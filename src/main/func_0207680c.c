#include "types.h"
#pragma opt_lifetimes off
extern s32 func_0205d368(void *buf, u32 id, u32 a, u32 b);
extern u8 *func_020fae00(void *p, u32 x, u32 y);
extern u8 *func_020fae50(u8 *p, u32 x, u32 y);
extern u32 *func_020fad98(u8 *p);
extern u8 *func_0207b898(u32 a);
extern u8 *func_0207b8dc(u8 *q, u32 a, u32 b);
extern s32 func_020621f8(u32 id);
extern s32 func_020b5980(u32 id, u32 k);
extern u32 func_020b5424(u32 id, u32 k);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02009650(void *d, void *s, u32 n);
extern u32 func_020634ec(u32 id);
extern u32 func_02063524(u32 id);
extern s32 func_02070478(void *p, u32 a, u32 b, const void *c, u32 d, u32 e, u32 f, u32 g);
extern u32 func_02062df8(u32 id, u32 k);
extern u32 func_02062e9c(u32 id, u32 k);
extern void func_020758d8(u8 *g, void *out, void *arr, s32 count, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 id, u32 a11, u32 a12, u32 a13, void *a14, u32 a15);
extern void func_020766e8(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void *h);
extern void *func_020415ec(void *list, void *n);
extern const u8 data_0211c8c8[];
extern const u8 data_0211c8d0[];

typedef struct Node { u8 pad[0x10]; u32 id; } Node;
typedef struct { u8 pad[0x14]; Node *f14; } Cx;
typedef struct { u32 a[2]; s32 s74; u8 pad[0x80 - 0x74 - 4 + 0]; } Dummy;
typedef struct {
    s32 s6c;
    u32 pad70;
    s32 s74;
    u32 pad78;
    u8 b7c[12];
    u8 b88[12];
} L;
typedef struct { u8 pad[0x1a]; u8 n : 4; u8 pad2 : 4; u8 f1b : 4; } H8;

void func_0207680c(u32 A, u8 *B, Cx *C)
{
    u8 *r4;
    Node *n;
    u8 *p;
    u32 r7;
    u8 *r8;
    s32 r9;
    u8 *r11;
    L l;
    u8 buf[0x14];
    u8 *p54;
    u8 *p50;
    u32 v4c;
    s32 v48;
    u32 x;
    u32 y;
    s32 cnt;
    s32 i;
    u32 v34;
    s32 t1;

    n = C->f14;
    if (n == 0) return;
    goto cond0;
body0:
    cnt = func_0205d368(buf, n->id, 0xff, 0xff);
    i = 0;
    p54 = B + 0x4c0;
    r11 = B + 0xb4;
    r4 = B + 0x6c;
    p50 = B + 0x328;
    goto cond1;
body1:
    x = buf[i * 2];
    y = buf[i * 2 + 1];
    p = func_020fae00(p50 + 0xc400, x, y);
    goto cond2;
body2:
    if (p[0x12] == 0) {
        p[0x12] = 1;
        r7 = (u32)func_0207b898(A);
        ((u8 *)r7)[0x35] = 0xc;
        r9 = func_020621f8(n->id);
        v48 = func_020b5980(n->id, 2);
        func_02009594(&l, 0, 0x2c);
        func_02009594(p54 + 0xc000, 0, 0xc);
        func_02009594(r11 + 0xc400, 0, 0xc);
        r8 = func_0207b8dc((u8 *)r7, 0, 0);
        *(u32 *)(r8 + 0x10) = n->id;
        ((H8 *)r8)->f1b = func_020b5424(n->id, 0x30);
        *(u16 *)(r8 + 0x18) = (*func_020fad98(p) << 20) >> 28;
        r7 = func_020634ec(n->id);
        v34 = func_02063524(n->id);
        if (r7 != 0) v34 = 0;
        l.s74 = func_02070478(r4 + 0xc400, 4, 0x4001, data_0211c8c8, n->id, (u32)func_020fad98(p), 0, 0);
        l.s6c = func_02070478(r4 + 0xc400, 0, 0x4001, data_0211c8d0, n->id, (u32)func_020fad98(p), l.s74, 0);
        func_02009650(p54 + 0xc000, l.b88, 0xc);
        func_02009650(r11 + 0xc400, l.b7c, 0xc);
        v4c = func_02062df8(n->id, 0x31f);
        func_020758d8(B, r8 + 0x60, &l, 1, v4c, func_02062e9c(n->id, 0x31f), 0, 0, 0, n->id, 0, 0, 0, C, 0);
        ((H8 *)r8)->n = ((H8 *)r8)->n + 1;
        if (r9 == 0) {
            r9 = func_020621f8(n->id) != 0;
        } else {
            r9 = 0;
        }
        if (v48 == 0) {
            t1 = func_020b5980(n->id, 2) != 0;
        } else {
            t1 = 0;
        }
        if (r9 != 0 || t1 != 0) {
            func_020766e8(n->id, 0, 0, r7, v34, 0, 0, C);
        }
    }
    p = func_020fae50(p, x, y);
cond2:
    if (p != 0) goto body2;
    i++;
cond1:
    if (i < cnt) goto body1;
    n = func_020415ec(C->f14, n);
    C->f14 = n;
cond0:
    if (n != 0) goto body0;
}
