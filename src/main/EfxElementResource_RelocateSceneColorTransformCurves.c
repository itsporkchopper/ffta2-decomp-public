#include "types.h"
#include "efx_element.h"
extern void EfxElementResource_RelocateBaseChannels(EfxElementResource *o, s32 t);
extern void Curve_RelocateColorTables(void *colorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateVectorTables(void *vectorCurveGroup, s32 relocationDelta);
u8 *EfxElementResource_RelocateSceneColorTransformCurves(EfxSceneColorElementResource *elementResource, s32 relocationDelta)
{
    EfxElementResource_RelocateBaseChannels(&elementResource->base, relocationDelta);
    Curve_RelocateColorTables(&elementResource->color, relocationDelta);
    Curve_RelocateVectorTables(&elementResource->sceneOffset, relocationDelta);
    Curve_RelocateVectorTables(&elementResource->sceneRoll, relocationDelta);
    return (u8 *)(elementResource + 1);
}
