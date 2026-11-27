#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
extern void EfxElementResource_RelocateBaseChannels();
extern void Curve_RelocateVectorTables(void *, u32);
extern void Curve_RelocateColorTables(void *, u32);
extern void Curve_RelocateLinearChannelTables(void *, u32);
extern void EfxElementResource_RelocateComponentBlock(void *, u32);
u8 *EfxElementResource_RelocatePositionHistoryChannels(u8 *a, u32 b)
{
    s32 i;
    EfxElementResource_RelocateBaseChannels();
    Curve_RelocateVectorTables(a + 0x50, b);
    Curve_RelocateColorTables(a + 0x84, b);
    Curve_RelocateLinearChannelTables(a + 0xc8, b);
    i = 0;
    goto c1;
b1: Curve_RelocateLinearChannelTables(a + 0xd8 + i * 16, b);
    i++;
c1: if (i < 3) goto b1;
    i = 0;
    goto c2;
b2: EfxElementResource_RelocateComponentBlock(a + 0x108 + i * 0xd8, b);
    i++;
c2: if (i < 2) goto b2;
    return a + 0x2bc;
}
