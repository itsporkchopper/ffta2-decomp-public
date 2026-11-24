#include "types.h"

typedef struct { vu32 src; vu32 dst; vu32 ctrl; } DmaReg;

void MIi_DmaSetParams_noInt(s32 n, u32 src, u32 dst, u32 ctrl) {
    DmaReg *d = (DmaReg *)0x40000b0 + n;
    d->src = src;
    d->dst = dst;
    d->ctrl = ctrl;
}
