#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

typedef struct {
    u32 w[7];
    u16 h1c;
    u16 h1e;
    u32 w20;
} D;

typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 b5;
    s8 b6;
    s8 b7;
    D d;
} Rec;

typedef struct {
    u8 h0[4];
    u32 count;
    u8 pad8[2];
    s8 hA;
    u8 padB[0x2c - 0xb];
    Rec rec[4];
} Buf;

typedef struct {
    u32 w0;
    D d;
} E;

typedef struct {
    u8 pad0[0x20];
    s32 w20;
    u8 pad24[0x28 - 0x24 + 4];
    u32 w2c;
    u8 pad30[4];
    Buf buf[2];
    E e[1];
} G;

extern G *data_ov009_02134e6c;
extern u8 *data_ov009_02134e64;
extern u8 *data_ov009_02134e68;
extern u8 data_ov009_02134e62[];

extern void func_0201e698(C *, u32, u32, u32, u32, u32, u32);
extern s32 func_0210cee4(void);
extern s32 func_0210ced4(void);
extern s32 func_ov009_02133bcc(C *c, s32 a, s32 b);
extern s32 func_0201e554(void *, u32, u32, u32, u32, u32);
extern s32 func_0210d52c(C *c, void *buf, void *p);
extern void func_0210dd04(C *c, u32 a);
extern s32 func_0210d550(void *buf);
extern s32 func_0210d59c(void *e, void *p);
extern void func_ov009_021341e0(C *c, u32 *p, s32 idx, u32 flag);
extern s32 func_0210d674(void *e, s32 a);
extern void func_02091a9c(s32 a);
extern s32 func_0210d93c(C *c, s32 x, void *p, void *q);
extern s32 func_0210d828(C *c, void *e, s32 n, void *p);
extern void func_0208a6a4(void *p, u32 a, u32 b);
extern s32 func_0210d6c4(void *b);
extern u32 func_ov009_021349a4(C *c, u32 a, u32 b);
extern void func_0210d6f4(void *a, void *b);
extern s32 func_0210d770(C *c, s32 k, void *p, void *q);
extern void func_ov009_02133ddc(C *c, u32 *p, s32 k);
extern void func_0201e80c(C *c, void *p, u32 a);
extern void func_ov009_02133db0(C *c, u32 a);
extern void func_0210cef4(s8 a);
extern void func_0210ceb4(s32 a);

u32 func_ov009_0213456c(C *c)
{
    u32 local14;
    u32 local10;
    s32 idx;
    s32 x;
    s32 y;
    s32 k;
    s32 n;
    Buf *b;
    Rec *r;
    D *d;
    u32 off;
    u8 *saved;
    s8 ci;

    func_0201e698(c, 0xcb94, 0x40, 1, 0, 0, 0);
    idx = func_0210cee4();
    for (;;) {
        idx = func_ov009_02133bcc(c, func_0210ced4(), idx);
        if (idx < 0) {
            if (func_0201e554(c, 0xcb95, 0x40, 0, 0, 0) == 0) {
                c->cb(8);
                return 0;
            }
            idx = data_ov009_02134e6c->w20;
            continue;
        }
        b = data_ov009_02134e6c->buf;
        if (func_0210d52c(c, b, data_ov009_02134e62) == 1) {
            func_0210dd04(c, 0x90ab);
            return 4;
        }
        n = func_0210d550(b);
        b = &b[n];
        if (func_0210d59c(b, &local14) == 0) {
            func_ov009_021341e0(c, &local10, idx, 0);
            return 3;
        }
        x = func_0210d674(b, idx);
        if (x >= 0) {
            func_02091a9c(idx + 1);
            if (func_0201e554(c, 0xcb85, 0x40, 0, 0, 0) != 0) {
                continue;
            }
            c->cb(8);
        }
        y = func_0210d93c(c, x, data_ov009_02134e64, data_ov009_02134e62);
        if (y != 0) {
            if (y == 2 && x >= 0) {
                b->rec[x].b5 = 1;
                if (func_0210d828(c, b, n, data_ov009_02134e62) == 1) {
                    func_0210dd04(c, 0x90a7);
                    return 4;
                }
            }
            func_ov009_021341e0(c, &local10, idx, y == 1);
            continue;
        }
        saved = data_ov009_02134e64;
        func_0208a6a4(saved + 0x269c, 0xe, 1);
        k = func_0210d6c4(b);
        if (x >= 0) {
            b->rec[x].b5 = 1;
        }
        off = k * 0x2c;
        r = (Rec *)((u8 *)b + 0x2c + off);
        ci = (s8)idx;
        r->b4 = 1;
        r->b5 = 0;
        r->b6 = ci;
        r->b7 = -1;
        b->count++;
        b->hA = ci;
        data_ov009_02134e6c->w2c = 1;
        func_02091a9c(idx + 1);
        local10 = func_ov009_021349a4(c, 0x90a5, 0x40);
        d = (D *)((u8 *)b + 0x34 + off);
        *d = b->rec[x].d;
        *(u16 *)((u8 *)b + 0x50 + off) |= 0x8000;
        func_0210d6f4(data_ov009_02134e68, saved + 8);
        if (func_0210d770(c, k, data_ov009_02134e68, data_ov009_02134e62) == 1) {
            func_ov009_02133ddc(c, &local10, k);
            return 4;
        }
        if (func_0210d828(c, b, (n + 1) & 1, data_ov009_02134e62) == 1) {
            func_ov009_02133ddc(c, &local10, k);
            return 4;
        }
        data_ov009_02134e6c->e[idx].d = *d;
        data_ov009_02134e6c->e[idx].w0 = 1;
        data_ov009_02134e6c->w2c = 0;
        func_0201e80c(c, &local10, 0);
        func_02091a9c(idx + 1);
        func_ov009_02133db0(c, 0xcb86);
        func_0210cef4(idx);
        func_0210ceb4(0);
        return 0;
    }
}
