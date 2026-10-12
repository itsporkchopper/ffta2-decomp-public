#include "types.h"

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);

typedef struct { vu32 src; vu32 dst; vu32 ctrl; } DmaReg;

void func_01ff84c0(s32 n, u32 src, u32 dst, u32 ctrl) {
    u32 old = func_02008b2c();
    DmaReg *d = (DmaReg *)0x40000b0 + n;
    d->src = src;
    d->dst = dst;
    d->ctrl = ctrl;
    {
        (void)*(vu32 *)0x40000b0;
        (void)*(vu32 *)0x40000b0;
    }
    if (n == 0) {
        d->src = 0;
        d->dst = 0;
        d->ctrl = 0x81400001;
    }
    func_02008b40(old);
}
