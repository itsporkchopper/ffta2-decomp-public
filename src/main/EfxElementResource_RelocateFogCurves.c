#include "types.h"
extern void EfxElementResource_RelocateBaseChannels(u8 *o, s32 t);
extern void Curve_RelocateColorTables(u8 *p, s32 t);
extern void Curve_RelocateChannelTables(u8 *p, s32 t);
u8 *EfxElementResource_RelocateFogCurves(u8 *o, s32 t)
{
    EfxElementResource_RelocateBaseChannels(o, t);
    Curve_RelocateColorTables(o + 0x50, t);
    Curve_RelocateChannelTables(o + 0x94, t);
    return o + 0xa8;
}
