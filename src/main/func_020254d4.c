#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    u8 b[0x100];
} Buf;

typedef struct {
    u8 b0;
    u8 pad1[3];
    u16 h4;
    u8 pad2[0x24c - 6];
} Req;

typedef struct Ent {
    u8 b0;
    u8 pad1[0x11];
    u8 name[0x18];
    u8 b2a;
    u8 pad2b;
    u32 w2c;
    u8 pad30[4];
} Ent;

typedef struct Grp {
    u8 b0;
    u8 b1;
    u8 pad2[0xe];
    u8 cnt;
    u8 pad11[3];
    Ent e[1];
} Grp;

typedef struct Lst {
    u8 pad[3];
    u8 cnt;
    u8 pad4[0x10];
    Grp *g[1];
} Lst;

typedef struct Top {
    u8 pad[4];
    u8 pad4[0x28];
    Lst *l[1];
} Top;

typedef struct N {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u16 h14;
    u8 b16 : 4;
    u8 b16h : 4;
    u8 b17;
    u32 w18;
    u32 w1c;
    u8 b20;
    u8 pad21[3];
    u32 w24;
} N;

typedef struct { u32 f0; u32 *e[128]; } TT;
extern TT *data_02128f34;
extern u8 data_02119800[];
extern u8 data_0211bf60[];
extern u8 data_0211bf70[];
extern u8 data_0211bf78[];
extern void func_02009594(void *, u32, u32);
extern void func_020304b8(u32);
extern void func_020304c8(void);
extern s32 func_020304dc(u32, u32);
extern u32 func_020278d8(void *);
extern u32 func_0204a244(u32);
extern void func_0204a254(u32);
extern s32 func_02014270(u8 *, u8 *);
extern void func_020140f0(u8 *, u8 *);
extern void func_020280a0(u32 *, u8 *, u32);

void func_020254d4(N *n)
{
    u32 i;
    u32 j;
    u32 *u;
    u32 *t;
    u32 k;
    Req q;
    Buf buf;
    u8 *r9;
    u8 *e;

    if (n->w24 == 5) {
        func_020304b8(5);
    }
    func_02009594(&q, 0, 0x24c);
    q.b0 = 1;
    q.h4 = n->h14;
    n->w4 = func_020278d8(&q);
    if (func_020304dc(func_0204a244(n->wc), n->w10) == 0) {
        func_0204a254(n->wc);
        if (n->w24 == 5) {
            func_020304c8();
        }
        n->b16 = 4;
        return;
    }
    func_0204a254(n->wc);
    i = 0;
    n->b16 = 8;
    u = data_02128f34->e[n->b20];
    goto ci;
bi:
    t = (u32 *)u[i + 0xb];
    if (t != 0) {
        j = 0;
        goto cj;
bj:
        r9 = (u8 *)t[j + 5];
        if (r9 != 0 && r9[1] == 2) {
            k = 0;
            goto ck;
bk:
            e = r9 + 0x14 + k * 0x34;
            if (e[0] == 5 && *(u32 *)(e + 0x2c) == 0 && e[0x2a] != 0) {
                buf = *(Buf *)data_02119800;
                if (func_02014270(e + 0x12, data_0211bf60) == 0
                    && func_02014270(e + 0x12, data_0211bf70) == 0
                    && func_02014270(e + 0x12, data_0211bf78) == 0) {
                    func_020140f0(buf.b, e + 0x12);
                    func_020280a0((u32 *)(e + 0x2c), buf.b, 0);
                }
            }
            k++;
ck:
            if (k < r9[0x10]) goto bk;
        }
        j++;
cj:
        if (j < ((u8 *)t)[3]) goto bj;
    }
    i++;
ci:
    if (i < 0x10) goto bi;
    if (n->w24 == 5) {
        func_020304c8();
    }
}
