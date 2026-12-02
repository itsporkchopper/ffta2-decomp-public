#include "types.h"
#include "efx_element.h"
extern void EfxElementResource_RelocateBaseChannels(EfxElementResource *, s32 a);
extern void Curve_RelocateVectorTables(void *, s32);
extern void Curve_RelocateColorTables(void *, s32);
u8 *EfxElementResource_RelocateActorPaletteTransformCurves(EfxActorPaletteElementResource *a, s32 b)
{
    EfxElementResource_RelocateBaseChannels(&a->base, b);
    Curve_RelocateVectorTables(&a->actorRotation, b);
    Curve_RelocateVectorTables(&a->actorScale, b);
    Curve_RelocateColorTables(&a->color, b);
    return (u8 *)(a + 1);
}
