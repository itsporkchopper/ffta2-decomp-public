#include "types.h"

typedef struct { u8 b[0x1c]; } Slot;

extern struct { Slot slots[8]; u32 handleCounter; u8 loadInProgress; } gEfxMapHandleEntries;
extern void MI_CpuFill8(void *, u32, u32);
extern void Efx_ReleaseInstancesByType(u32);

#pragma opt_strength_reduction off
void EfxMap_Init(void)
{
    s32 handleEntryIndex;

    handleEntryIndex = 0;
    goto c;
b:
    MI_CpuFill8(&gEfxMapHandleEntries.slots[handleEntryIndex], 0, 0x1c);
    handleEntryIndex++;
c:
    if (handleEntryIndex < 8) goto b;
    gEfxMapHandleEntries.handleCounter = 0;
    gEfxMapHandleEntries.loadInProgress = 0;
    Efx_ReleaseInstancesByType(3);
}
