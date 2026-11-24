#include "types.h"

typedef struct {
    u8 pad0[0xc];
    u32 fc;
    u32 f10;
    u32 f14;
} T;

extern T gPowerManagementState;
extern void func_0200ea24(u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern u32 OS_DisableIrqMask(u32);
extern void OS_SetIrqMask(u32);
extern s32 CTRDG_IsExisting(void);
extern u32 func_0200e960(void);
extern void func_0200e5b4(u32 *, u32 *);
extern void func_0200e4b8(u32, u32);
extern s32 func_0200e238(u32, u32);
extern void OS_Halt(void);
extern void func_0200e86c(u32, u32, u32, u32);
extern void func_0200e414(u32);
extern void func_0200e58c(void);
extern void OS_SpinWait(u32);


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
    func_0200ea24(gPowerManagementState.fc);
    ime = *(vu16 *)0x4000208;
    *(vu16 *)0x4000208 = 0;
    l.s0 = OS_DisableInterrupts();
    l.s1 = OS_DisableIrqMask(0x3fffff);
    OS_SetIrqMask(0x40000);
    OS_RestoreInterrupts(l.s0);
    *(vu16 *)0x4000208;
    *(vu16 *)0x4000208 = 1;
    if (a & 8) {
        if (*(u16 *)0x27ffc40 == 2) {
            a &= ~8;
        }
    }
    if (a & 0x10) {
        if (CTRDG_IsExisting() == 0) {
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
    OS_Halt();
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
    OS_SpinWait(0x708100);
    OS_DisableInterrupts();
    OS_SetIrqMask(l.s1);
    OS_RestoreInterrupts(l.s0);
    *(vu16 *)0x4000208;
    *(vu16 *)0x4000208 = ime;
    if (flag != 0) {
        func_0200e58c();
    }
    func_0200ea24(gPowerManagementState.f14);
}
