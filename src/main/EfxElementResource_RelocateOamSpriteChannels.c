#include "efx_resource_node.h"
#include "types.h"
#include "efx_element.h"

extern void EfxElementResource_RelocateBaseChannels(EfxElementResource *s, s32 a);
extern void Curve_RelocateColorTables(void *colorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateVectorTables(void *vectorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateLinearChannelTables(void *channel, s32 k);

void *EfxElementResource_RelocateOamSpriteChannels(EfxOamSpriteElementResource *s, s32 a)
{
    EfxElementResource_RelocateBaseChannels(&s->base, a);
    Curve_RelocateColorTables(&s->color, a);
    Curve_RelocateVectorTables(&s->position, a);
    Curve_RelocateVectorTables(&s->rotation, a);
    Curve_RelocateVectorTables(&s->scale, a);
    Curve_RelocateLinearChannelTables(&s->blendCoefficientA, a);
    Curve_RelocateLinearChannelTables(&s->blendCoefficientB, a);
    s->paletteResource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x5b, s->paletteNumber);
    s->oamSpriteResource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x5c, s->oamSpriteNumber);
    return s + 1;
}
