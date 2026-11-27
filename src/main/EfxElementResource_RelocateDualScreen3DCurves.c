#include "types.h"
extern u8 *EfxElementResource_RelocateBaseChannels(u8 *, u32);
extern void Curve_RelocateColorTables(void *, u32);
extern void Curve_RelocateVectorTables(void *, u32);
extern void Curve_RelocateLinearChannelTables(void *, u32);
u8 *EfxElementResource_RelocateDualScreen3DCurves(u8 *o, u32 a)
{
    EfxElementResource_RelocateBaseChannels(o, a);
    Curve_RelocateColorTables(o + 0x50, a);
    Curve_RelocateVectorTables(o + 0x94, a);
    Curve_RelocateVectorTables(o + 0xc8, a);
    Curve_RelocateLinearChannelTables(o + 0xfc, a);
    Curve_RelocateVectorTables(o + 0x10c, a);
    Curve_RelocateLinearChannelTables(o + 0x140, a);
    Curve_RelocateLinearChannelTables(o + 0x150, a);
    Curve_RelocateColorTables(o + 0x160, a);
    return o + 0x1a8;
}
