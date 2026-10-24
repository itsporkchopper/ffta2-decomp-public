#include "types.h"

typedef struct {
    u8 pad0[0xc];
    u32 fc;
    u32 f10;
    u32 f14;
} T;

extern T data_02120a0c;
extern void func_0200ea24(u32);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern u32 func_02006768(u32);
extern void func_0200670c(u32);
extern s32 func_02010904(void);
extern u32 func_0200e960(void);
extern void func_0200e5b4(u32 *, u32 *);
extern void func_0200e4b8(u32, u32);
extern s32 func_0200e238(u32, u32);
extern void func_02008ea8(void);
extern void func_0200e86c(u32, u32, u32, u32);
extern void func_0200e414(u32);
extern void func_0200e58c(void);
extern void func_02008b9c(u32);


#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void func_0200e63c(u32 pa, u32 pb, u32 pc)
{
    u32 flag;
    u32 n;
    u32 t0;
    u32 t1;
    u32 d0;
    u32 ime;
    u32 b;
    u32 a;
    u32 c;
    struct {
        u32 sv, s1, s0;
        vu32 w;
        u32 y, x;
    } l;

    a = pa;
    b = pb;
    c = pc;
    flag = 0;
    d0 = 0;
    func_0200ea24(data_02120a0c.fc);
    ime = *(vu16 *)0x4000208;
    *(vu16 *)0x4000208 = 0;
    l.s0 = func_02008b2c();
    l.s1 = func_02006768(0x3fffff);
    func_0200670c(0x40000);
    func_02008b40(l.s0);
    *(vu16 *)0x4000208;
    *(vu16 *)0x4000208 = 1;
    if (a & 8) {
        if (*(u16 *)0x27ffc40 == 2) {
            a &= ~8;
        }
    }
    if (a & 0x10) {
        if (func_02010904() == 0) {
            a &= ~0x10;
        }
    }
    t0 = *(u32 *)0x4000000;
    t1 = *(u32 *)0x4001000;
    l.sv = func_0200e960();
    func_0200e5b4(&l.x, &l.y);
    func_0200e4b8(2, 0);
    l.w = *(vu32 *)0x27ffc3c;
    do {
        n = *(vu32 *)0x27ffc3c;
    } while (l.w == n);
    l.w = *(vu32 *)0x27ffc3c;
    *(vu32 *)0x4000000 &= ~0x30000;
    *(vu32 *)0x4001000 &= ~0x10000;
    do {
        n = *(vu32 *)0x27ffc3c;
    } while (l.w == n);
    l.w = *(vu32 *)0x27ffc3c;
    do {
        n = *(vu32 *)0x27ffc3c;
    } while (l.w == n);
    d0 = (u16)(a | (l.x << 5) | (l.y << 6));
    while (func_0200e238(d0, (u16)(b | c)) != 0) {
    }
    func_02008ea8();
    if (a & 8) {
        if (*(u32 *)0x4000214 & 0x100000) {
            flag = 1;
        }
    }
    if (flag == 0) {
        if (l.sv == 1) {
            func_0200e86c(1, 1, 1, 1);
        } else {
            func_0200e414(1);
        }
        *(u32 *)0x4000000 = t0;
        *(u32 *)0x4001000 = t1;
    }
    func_02008b9c(0x708100);
    func_02008b2c();
    func_0200670c(l.s1);
    func_02008b40(l.s0);
    *(vu16 *)0x4000208;
    *(vu16 *)0x4000208 = ime;
    if (flag != 0) {
        func_0200e58c();
    }
    func_0200ea24(data_02120a0c.f14);
}
