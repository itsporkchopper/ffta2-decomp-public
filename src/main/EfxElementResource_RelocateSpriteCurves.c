#include "efx_resource_node.h"
#include "types.h"
#include "efx_element.h"

extern void *EfxElementResource_RelocateBaseChannels(void *p, s32 a);
extern void Curve_RelocateColorTables(void *colorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateVectorTables(void *vectorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateLinearChannelTables(void *channel, s32 k);

void *EfxElementResource_RelocateSpriteCurves(EfxSpriteElementResource *p, s32 relocationDelta)
{
    EfxElementResource_RelocateBaseChannels(&p->base, relocationDelta);
    Curve_RelocateColorTables(&p->color, relocationDelta);
    Curve_RelocateVectorTables(&p->rotation, relocationDelta);
    Curve_RelocateVectorTables(&p->scale, relocationDelta);
    Curve_RelocateLinearChannelTables(&p->drawSortDepthBias, relocationDelta);
    Curve_RelocateLinearChannelTables(&p->unk_11c, relocationDelta);
    p->spriteResource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x50, p->spriteNumber);
    p->spriteSequenceResource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x51, p->spriteSequenceNumber);
    if (p->base.usePositionCurve == 0) {
    } else if (p->base.usePositionCurve == 1) {
        Curve_RelocateVectorTables(&p->position, relocationDelta);
    }
    return p + 1;
}
