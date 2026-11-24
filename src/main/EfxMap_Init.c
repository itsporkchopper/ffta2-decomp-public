#include "types.h"

typedef struct { u8 b[0x1c]; } Slot;

extern struct { Slot slots[8]; u32 e0; u8 e4; } data_02127f28;
extern void MI_CpuFill8(void *, u32, u32);
extern void Efx_ReleaseInstancesByType(u32);

#pragma opt_strength_reduction off
void EfxMap_Init(void)
{
    s32 i;

    i = 0;
    goto c;
b:
    MI_CpuFill8(&data_02127f28.slots[i], 0, 0x1c);
    i++;
c:
    if (i < 8) goto b;
    data_02127f28.e0 = 0;
    data_02127f28.e4 = 0;
    Efx_ReleaseInstancesByType(3);
}
