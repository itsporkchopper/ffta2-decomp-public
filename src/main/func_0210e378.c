#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u8 pad[0xc]; u16 f0c; u16 f0e; } G;
extern G gItemInfoDetailPanel;
extern s32 gItemInfoDetailTextHandles[];

extern void MI_CpuFill8(void *p, u32 v, u32 n);

void func_0210e378(void)
{
    s32 i;
    MI_CpuFill8(&gItemInfoDetailPanel, 0, 0x50);
    gItemInfoDetailPanel.f0c = 0x180;
    gItemInfoDetailPanel.f0e = 0x60;
    i = 0;
    goto c;
b:
    gItemInfoDetailTextHandles[i] = -1;
    ((u16 *)(gItemInfoDetailTextHandles + 10))[i] = -1;
    i++;
c:
    if (i < 10) goto b;
}
