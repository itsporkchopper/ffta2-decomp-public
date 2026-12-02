#include "efx_resource_node.h"
#include "types.h"
#include "efx_element.h"

extern void *EfxElementResource_RelocateBaseChannels(void *p, s32 a);
extern void Curve_RelocateColorTables(void *colorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateVectorTables(void *vectorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateChannelTables(void *channel, s32 k);
extern void Curve_RelocateLinearChannelTables(void *channel, s32 k);
extern u8 *EfxElementResource_RelocateComponentBlock(EfxElementComponentResource *self, s32 relocationDelta);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void *EfxElementResource_RelocateAndResolveReferences(EfxMeshElementResource *elementResource, s32 relocationDelta)
{
    u8 *referenceSelectors;
    s32 i;
    EfxElementResource_RelocateBaseChannels(&elementResource->base, relocationDelta);
    Curve_RelocateColorTables(&elementResource->color, relocationDelta);
    Curve_RelocateVectorTables(&elementResource->rotation, relocationDelta);
    Curve_RelocateVectorTables(&elementResource->scale, relocationDelta);
    Curve_RelocateVectorTables(&elementResource->position, relocationDelta);
    Curve_RelocateChannelTables(&elementResource->meshSelector, relocationDelta);
    Curve_RelocateLinearChannelTables(&elementResource->drawSortDepthBias, relocationDelta);
    i = 0;
    goto c1;
b1:
    EfxElementResource_RelocateComponentBlock(&elementResource->components[i], relocationDelta);
    i++;
c1:
    if (i < 4) goto b1;
    referenceSelectors = elementResource->meshNumbers;
    i = 0;
    goto c2;
b2:
    if (referenceSelectors[i] != 0) {
        elementResource->meshResources[i] = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x54, referenceSelectors[i]);
    } else {
        elementResource->meshResources[i] = 0;
    }
    i++;
c2:
    if (i < 0x20) goto b2;
    return elementResource + 1;
}
