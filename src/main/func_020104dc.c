#include "types.h"
typedef struct { u32 *f0; u32 f4; u8 pad8[0x114 - 8]; u32 f114; } S;
extern s32 func_0200ac78(u32, u32);
extern s32 func_0200ac9c(u32, u32, u32);
extern void func_02008b9c(u32);
extern void func_02007b7c(void *, u32);
extern void func_02007ba0(void);
extern void func_02007b44(void *, u32);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_020072d4(u32);
BOOL func_020104dc(S *p, u32 a, s32 n) {
    u32 irq;
    u32 v;
    u32 *q;
    if ((((volatile S *)p)->f114 & 2) == 0) {
        p->f114 |= 2;
        if (func_0200ac78(0xb, 1) == 0) {
            do {
                func_02008b9c(100);
            } while (func_0200ac78(0xb, 1) == 0);
        }
        func_020104dc(p, 0, 1);
    }
    func_02007b7c(p->f0, 0x60);
    func_02007ba0();
    for (;;) {
        p->f4 = a;
        p->f114 |= 0x20;
        while (func_0200ac9c(0xb, a, 1) < 0) {
        }
        if (a == 0) {
            q = p->f0;
            while (func_0200ac9c(0xb, (u32)q, 1) < 0) {
            }
        }
        irq = func_02008b2c();
        while ((p->f114 & 0x20) != 0) {
            func_020072d4(0);
        }
        func_02008b40(irq);
        func_02007b44(p->f0, 0x60);
        v = *p->f0;
        if (v != 4) break;
        if (--n <= 0) break;
    }
    return v == 0;
}
