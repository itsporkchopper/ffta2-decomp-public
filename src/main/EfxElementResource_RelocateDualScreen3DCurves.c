#include "types.h"
#include "efx_element.h"
extern void EfxElementResource_RelocateBaseChannels(EfxElementResource *, s32);
extern void Curve_RelocateColorTables(void *, s32);
extern void Curve_RelocateVectorTables(void *, s32);
extern void Curve_RelocateLinearChannelTables(void *, s32);
void *EfxElementResource_RelocateDualScreen3DCurves(EfxDualScreen3DElementResource *o, s32 a)
{
    EfxElementResource_RelocateBaseChannels(&o->base, a);
    Curve_RelocateColorTables(&o->color, a);
    Curve_RelocateVectorTables(&o->rotation, a);
    Curve_RelocateVectorTables(&o->scale, a);
    Curve_RelocateLinearChannelTables(&o->depthSortOffset, a);
    Curve_RelocateVectorTables(&o->translation, a);
    Curve_RelocateLinearChannelTables(&o->captureBlendCoefficientA, a);
    Curve_RelocateLinearChannelTables(&o->captureBlendCoefficientB, a);
    Curve_RelocateColorTables(&o->clearColor, a);
    return o + 1;
}
