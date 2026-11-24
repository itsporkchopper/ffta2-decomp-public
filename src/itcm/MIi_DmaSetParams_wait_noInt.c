#include "types.h"

typedef struct { vu32 src; vu32 dst; vu32 ctrl; } DmaReg;

void MIi_DmaSetParams_wait_noInt(s32 n, u32 src, u32 dst, u32 ctrl) {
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
    {
        (void)*(vu32 *)0x40000b0;
        (void)*(vu32 *)0x40000b0;
    }
}
