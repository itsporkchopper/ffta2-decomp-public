#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

typedef struct {
    u32 w0[10];
    u16 fullUpdateTypeMask;
    u16 h2a;
    u16 h2c;
    u16 h2e;
    u16 h30;
    u16 pad32;
    u32 w34;
    u32 w38;
    u8 b3c;
    u8 b3d;
    u8 b3e;
    u8 pad3f[0x12];
    u16 h52;
    u16 h54;
} EfxInstanceResourceInitializationView;

extern EfxInstanceResourceInitializationView gEfxResourceGroupsByType;
extern u32 gEfxInstancesByType[];
extern u32 gEfxInitStateZeroedWordPair[];
extern void MI_CpuFill8(void *, u32, u32);

void Efx_InitInstanceAndResourceState(void)
{
    s32 clearWordIndex;

    MI_CpuFill8(&gEfxResourceGroupsByType, 0, 0x58);
    clearWordIndex = 0;
    goto c1;
b1:
    ((u32 *)&gEfxResourceGroupsByType)[clearWordIndex] = 0;
    gEfxInstancesByType[clearWordIndex] = 0;
    clearWordIndex++;
c1:
    if (clearWordIndex < 4) goto b1;
    gEfxResourceGroupsByType.fullUpdateTypeMask = 0xf;
    gEfxResourceGroupsByType.h2a = 0xf;
    gEfxResourceGroupsByType.h2c = 0xf;
    gEfxResourceGroupsByType.h2e = 0;
    gEfxResourceGroupsByType.h30 = 0;
    gEfxResourceGroupsByType.w34 = 0;
    clearWordIndex = 0;
    goto c2;
b2:
    gEfxInitStateZeroedWordPair[clearWordIndex] = 0;
    clearWordIndex++;
c2:
    if (clearWordIndex < 2) goto b2;
    gEfxResourceGroupsByType.w38 = 0;
    gEfxResourceGroupsByType.b3c = 0;
    gEfxResourceGroupsByType.b3d = 0;
    gEfxResourceGroupsByType.b3e = 0;
    gEfxResourceGroupsByType.h52 = 0x3c;
    gEfxResourceGroupsByType.h54 = 4;
}
