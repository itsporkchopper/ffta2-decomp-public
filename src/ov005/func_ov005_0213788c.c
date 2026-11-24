#include "types.h"
#pragma opt_lifetimes off

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct O { u8 pad[0x7c]; void *p; } O;
typedef struct G { u8 pad[0x3ee]; s8 f3ee; u8 pad1[4]; s8 f3f3; s32 v3f4; } G;
extern G *data_ov005_02138dc0;
extern O *func_020b1cfc(s32, s32, void *, s32);
extern void func_ov005_02137160(void);
extern void func_ov005_021376b8(void);
extern void func_ov005_021374c0(void);
extern void func_020e0efc(s32, s32, s32);
extern void func_020e0ac0(s32, s32, s32, s32);
extern void func_020b48f4(void *, s32);
extern void func_020b274c(void *, s32);
extern u32 Pad_GetPressed(void);
extern s32 func_020e0cc0(s32);
extern void func_020ca4ac(void);
extern void func_020a2ae8(s32);
extern void func_020e0bfc(s32, s32);
extern void Pad_ClearPressed(void);
extern void func_020e0b90(s32);
extern void func_020b26d8(void *);
extern s32 func_020b204c(void *);

void func_ov005_0213788c(C *c)
{
    O *a, *b;
    u32 r;
    data_ov005_02138dc0->f3ee = 0;
    data_ov005_02138dc0->v3f4 = 1;
    a = func_020b1cfc(0, 0x1c4, func_ov005_02137160, 0);
    b = func_020b1cfc(0, 0x1c4, func_ov005_021376b8, 0);
    func_ov005_021374c0();
    func_020e0efc(0, 0, -0xac);
    func_020e0ac0(0, 0x80, 0x3e98, 0);
    func_020e0efc(2, 0, 0xad);
    func_020e0ac0(1, 0x81, 0x23de, 0);
    func_020b48f4(b->p, 0);
    func_020b274c(b, 0);
    for (;;) {
        s32 s = data_ov005_02138dc0->f3ee;
        if (s > 1) break;
        if (s == 1) {
            r = Pad_GetPressed();
            if (func_020e0cc0(0x80) == 3) {
                r = 0x400;
                func_020ca4ac();
                c->cb(1);
            }
            if (r & 0x400) {
                func_020a2ae8(0xc);
                func_020b274c(b, 1);
                func_020e0bfc(0x80, 0);
                func_020b48f4(a->p, 0);
                func_020b48f4(b->p, 1);
                data_ov005_02138dc0->v3f4 = 0;
                Pad_ClearPressed();
                for (;;) {
                    r = Pad_GetPressed();
                    if (data_ov005_02138dc0->f3f3 != 0) {
                        r = 2;
                        func_020ca4ac();
                        c->cb(1);
                    }
                    if (r & 2) {
                        func_020a2ae8(4);
                        break;
                    }
                    c->cb(1);
                }
                Pad_ClearPressed();
                data_ov005_02138dc0->v3f4 = 1;
                func_020b48f4(b->p, 0);
                func_020b48f4(a->p, 1);
                func_020b274c(b, 0);
                func_020e0bfc(0x80, 1);
            }
        }
        c->cb(1);
    }
    func_020e0b90(0x80);
    func_020e0b90(0x81);
    func_020b26d8(a);
    func_020b26d8(b);
w1:
    if (func_020b204c(a) == 0) {
        c->cb(1);
        goto w1;
    }
w2:
    if (func_020b204c(b) == 0) {
        c->cb(1);
        goto w2;
    }
}

#pragma opt_lifetimes reset
