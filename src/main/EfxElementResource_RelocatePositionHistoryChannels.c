#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "efx_element.h"
extern void EfxElementResource_RelocateBaseChannels(EfxElementResource *p, s32 a);
extern void Curve_RelocateVectorTables(void *, s32);
extern void Curve_RelocateColorTables(void *, s32);
extern void Curve_RelocateLinearChannelTables(void *, s32);
extern void EfxElementResource_RelocateComponentBlock(void *, s32);
u8 *EfxElementResource_RelocatePositionHistoryChannels(EfxRibbonElementResource *a, s32 b)
{
    s32 i;
    EfxElementResource_RelocateBaseChannels(&a->base, b);
    Curve_RelocateVectorTables(&a->position, b);
    Curve_RelocateColorTables(&a->color, b);
    Curve_RelocateLinearChannelTables(&a->depthSortOffset, b);
    i = 0;
    goto c1;
b1: Curve_RelocateLinearChannelTables(&a->halfWidths[i], b);
    i++;
c1: if (i < 3) goto b1;
    i = 0;
    goto c2;
b2: EfxElementResource_RelocateComponentBlock(&a->components[i], b);
    i++;
c2: if (i < EFX_RIBBON_ELEMENT_COMPONENT_COUNT) goto b2;
    return (u8 *)(a + 1);
}
