#include "types.h"
extern void EfxElementResource_RelocateBaseChannels(u8 *o, s32 t);
extern void Curve_RelocateColorTables(u8 *p, s32 t);
extern void Curve_RelocateVectorTables(u8 *p, s32 t);
u8 *EfxElementResource_RelocateSceneColorTransformCurves(u8 *o, s32 t)
{
    EfxElementResource_RelocateBaseChannels(o, t);
    Curve_RelocateColorTables(o + 0x50, t);
    Curve_RelocateVectorTables(o + 0x94, t);
    Curve_RelocateVectorTables(o + 0xc8, t);
    return o + 0x104;
}
