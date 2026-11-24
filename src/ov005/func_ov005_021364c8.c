#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct B { u8 pad[0x9f]; u8 x : 3; u8 f : 1; } B;
typedef struct G {
    u8 pad0[0x34];
    void *h;
    u8 pad1[4];
    void *v3c;
    void *v40;
    void *v44;
    u8 pad2[0x158 - 0x48];
    u32 v158;
} G;
extern G *data_ov005_02138dc0;
extern u16 data_ov005_02138d40[];
extern u16 data_ov005_02138ccc[];
extern u32 data_02131cd8;
extern u8 *func_020e89a0(void);
extern void func_020538e0(void *);
extern s32 Obj_GetStateById(void *);
extern s32 func_020d0bf8(s32);
extern void func_020a2ae8(s32);
extern s32 func_02053a58(void *);
extern void func_ov005_02136210(u32, s32);
extern void func_02053924(void *);
extern void func_02053754(void *);
extern void func_ov005_02136334(C *);
extern void func_ov005_021364a0(void);
extern void func_ov005_02136458(C *, s32);
extern void func_0205448c(void *, s32);
extern s32 func_02053d0c(void *);
extern void func_ov005_021363c8(C *, u32, s32);
extern void *func_ov005_0213402c(s32);
extern void func_020b26d8(void *);
extern s32 func_020b204c(void *);
extern s32 func_ov005_021335f8(void);

s32 func_ov005_021364c8(C *c, s32 d, void *h, ...)
{
    struct B *B = (struct B *)func_020e89a0();
    s32 s, prev, r4;
    void *p;
again:
    func_020538e0(h);
    prev = d - 1;
    for (;;) {
        s = Obj_GetStateById(h);
        if (s == 7) break;
        if (s == 9) {
            if (func_020d0bf8(0x4a) == 0) {
                func_020a2ae8(10);
                c->cb(1);
                continue;
            }
            func_020a2ae8(4);
            d = 4;
            break;
        }
        d = func_02053a58(h);
        if (d != prev) {
            prev = d;
            func_ov005_02136210(data_ov005_02138d40[d], 1);
        }
        c->cb(1);
    }
    func_02053924(h);
    func_02053754(&h);
    if (func_020d0bf8(0x4a) == 0) {
        func_ov005_02136210(0xac51, 1);
    } else {
        func_ov005_02136210(data_ov005_02138ccc[d], 1);
    }
w1:
    if (Obj_GetStateById(h) != 6) {
        c->cb(1);
        goto w1;
    }
    func_ov005_02136334(c);
    if (func_020d0bf8(0x4a) == 0) {
        func_ov005_021364a0();
        func_ov005_02136210(0xac02, 1);
        func_ov005_02136334(c);
        func_ov005_02136458(c, 6);
    } else if (d == 0) {
        func_0205448c(data_ov005_02138dc0->h, 1);
        func_ov005_02136210(0xac01, 1);
        for (;;) {
            s = Obj_GetStateById(data_ov005_02138dc0->h);
            if (s == 7) {
                s32 t = func_02053a58(data_ov005_02138dc0->h);
                if (t == func_02053d0c(data_ov005_02138dc0->h)) r4 = 0;
                else r4 = 1;
                break;
            }
            if (s == 9) {
                r4 = 1;
                break;
            }
            c->cb(1);
        }
        func_0205448c(data_ov005_02138dc0->h, 0);
        if (r4 == 0) {
            if (data_ov005_02138dc0->v158 < data_02131cd8) {
                func_ov005_02136210(0xac03, 1);
                r4 = 1;
            } else {
                func_ov005_021364a0();
                func_ov005_02136210(0xac02, 1);
                func_ov005_021363c8(c, data_02131cd8, 10);
            }
        } else {
            func_ov005_02136210(0xac04, 1);
        }
        func_ov005_02136334(c);
        if (r4 == 1) {
            h = func_ov005_0213402c(d);
            goto again;
        }
        func_ov005_02136458(c, 6);
    } else {
        func_ov005_02136458(c, 6);
    }
    data_ov005_02138dc0->h = (void *)-1;
    if (d != 0 || B->f == 0) {
        if (data_ov005_02138dc0->v44 != 0) func_020b26d8(data_ov005_02138dc0->v44);
    }
    if (data_ov005_02138dc0->v3c != 0) func_020b26d8(data_ov005_02138dc0->v3c);
    if (func_ov005_021335f8() != 0) {
        if (data_ov005_02138dc0->v40 != 0) func_020b26d8(data_ov005_02138dc0->v40);
    }
    if (d != 0 || B->f == 0) {
        p = data_ov005_02138dc0->v44;
        if (p != 0) {
            wl1:
            if (func_020b204c(p) == 0) {
                c->cb(1);
                goto wl1;
            }
            data_ov005_02138dc0->v44 = 0;
        }
    }
    p = data_ov005_02138dc0->v3c;
    if (p != 0) {
        wl2:
        if (func_020b204c(p) == 0) {
            c->cb(1);
            goto wl2;
        }
        data_ov005_02138dc0->v3c = 0;
    }
    if (func_ov005_021335f8() != 0) {
        p = data_ov005_02138dc0->v40;
        if (p != 0) {
            wl3:
            if (func_020b204c(p) == 0) {
                c->cb(1);
                goto wl3;
            }
            data_ov005_02138dc0->v40 = 0;
        }
    }
    return d;
}
