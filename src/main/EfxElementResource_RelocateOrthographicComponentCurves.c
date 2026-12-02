#include "types.h"
#include "efx_element.h"

extern void *EfxElementResource_RelocateBaseChannels(EfxElementResource *p, s32 a);
extern void Curve_RelocateColorTables(void *colorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateVectorTables(void *vectorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateChannelTables(void *channel, s32 k);
extern void EfxElementResource_RelocateComponentBlock(void *self, s32 relocationDelta);

#pragma opt_strength_reduction off
void *EfxElementResource_RelocateOrthographicComponentCurves(EfxOrthographicElementResource *p, s32 relocationDelta)
{
    s32 i;
    EfxElementResource_RelocateBaseChannels(&p->base, relocationDelta);
    Curve_RelocateColorTables(&p->color, relocationDelta);
    i = 0;
    goto cond;
body:
    Curve_RelocateVectorTables(&p->quadPosition[i], relocationDelta);
    Curve_RelocateChannelTables(&p->quadRotation[i], relocationDelta);
    Curve_RelocateVectorTables(&p->quadScale[i], relocationDelta);
    Curve_RelocateVectorTables(&p->textureScale[i], relocationDelta);
    EfxElementResource_RelocateComponentBlock(&p->components[i], relocationDelta);
    i++;
cond:
    if (i < EFX_ORTHOGRAPHIC_ELEMENT_COMPONENT_COUNT) goto body;
    return p + 1;
}
#pragma opt_strength_reduction reset
