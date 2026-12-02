#include "efx_resource_node.h"
#include "types.h"
#include "efx_element.h"

extern void EfxElementResource_RelocateBaseChannels(EfxElementResource *p, s32 a);
extern void Curve_RelocateColorTables(void *colorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateVectorTables(void *vectorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateLinearChannelTables(void *channel, s32 k);

void *EfxElementResource_RelocateBg3Curves(EfxBg3ElementResource *s, s32 q)
{
    EfxElementResource_RelocateBaseChannels(&s->base, q);
    Curve_RelocateColorTables(&s->color, q);
    Curve_RelocateVectorTables(&s->position, q);
    Curve_RelocateVectorTables(&s->rotation, q);
    Curve_RelocateVectorTables(&s->scale, q);
    Curve_RelocateLinearChannelTables(&s->blendCoefficientA, q);
    Curve_RelocateLinearChannelTables(&s->blendCoefficientB, q);
    s->bg3Resource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x5d, s->bg3Number);
    return s + 1;
}
