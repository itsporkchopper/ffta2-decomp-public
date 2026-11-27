#include "types.h"

typedef struct { u8 b[0x1c]; } Slot;

extern struct { Slot slots[8]; u32 e0; u8 e4; } gEfxMapHandleEntries;
extern void MI_CpuFill8(void *, u32, u32);
extern void Efx_ReleaseInstancesByType(u32);

#pragma opt_strength_reduction off
void EfxMap_Init(void)
{
    s32 i;

    i = 0;
    goto c;
b:
    MI_CpuFill8(&gEfxMapHandleEntries.slots[i], 0, 0x1c);
    i++;
c:
    if (i < 8) goto b;
    gEfxMapHandleEntries.e0 = 0;
    gEfxMapHandleEntries.e4 = 0;
    Efx_ReleaseInstancesByType(3);
}
