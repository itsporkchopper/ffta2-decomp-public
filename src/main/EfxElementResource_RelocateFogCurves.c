#include "types.h"
#include "efx_element.h"
extern void EfxElementResource_RelocateBaseChannels(EfxElementResource *o, s32 t);
extern void Curve_RelocateColorTables(void *colorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateChannelTables(void *channel, s32 k);
u8 *EfxElementResource_RelocateFogCurves(EfxFogElementResource *o, s32 t)
{
    EfxElementResource_RelocateBaseChannels(&o->base, t);
    Curve_RelocateColorTables(&o->color, t);
    Curve_RelocateChannelTables(&o->density, t);
    return (u8 *)(o + 1);
}
