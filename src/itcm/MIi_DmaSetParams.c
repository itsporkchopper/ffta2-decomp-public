#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

typedef struct { vu32 src; vu32 dst; vu32 ctrl; } DmaReg;

void MIi_DmaSetParams(s32 n, u32 src, u32 dst, u32 ctrl) {
    u32 old = OS_DisableInterrupts();
    DmaReg *d = (DmaReg *)0x40000b0 + n;
    d->src = src;
    d->dst = dst;
    d->ctrl = ctrl;
    OS_RestoreInterrupts(old);
}
