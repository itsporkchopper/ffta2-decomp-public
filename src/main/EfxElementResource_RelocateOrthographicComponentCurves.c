#include "types.h"

extern void *EfxElementResource_RelocateBaseChannels(void *p, s32 a);
extern void Curve_RelocateColorTables(void *p, s32 a);
extern void Curve_RelocateVectorTables(void *p, s32 a);
extern void Curve_RelocateChannelTables(void *p, s32 a);
extern void EfxElementResource_RelocateComponentBlock(void *p, s32 a);

#pragma opt_strength_reduction off
void *EfxElementResource_RelocateOrthographicComponentCurves(u8 *p, s32 a)
{
    s32 i;
    EfxElementResource_RelocateBaseChannels(p, a);
    Curve_RelocateColorTables(p + 0x50, a);
    i = 0;
    goto cond;
body:
    {
        s32 k = i * 0x34;
        Curve_RelocateVectorTables(p + 0x94 + k, a);
        Curve_RelocateChannelTables(p + 0xfc + i * 0x10, a);
        Curve_RelocateVectorTables(p + 0x11c + k, a);
        Curve_RelocateVectorTables(p + 0x184 + k, a);
        EfxElementResource_RelocateComponentBlock(p + 0x1ec + i * 0xd8, a);
    }
    i++;
cond:
    if (i < 2) goto body;
    return p + 0x3b0;
}
#pragma opt_strength_reduction reset
