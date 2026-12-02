#include "efx_resource_node.h"
#include "types.h"
#include "efx_node.h"
#pragma opt_strength_reduction off

extern void *EfxNodeResource_RelocateCommonTables(EfxNodeResource *nodeResource, s32 relocationDelta);
extern void Curve_RelocateVectorTables(void *vectorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateChannelTables(void *channel, s32 k);

u8 *EfxNodeResource_RelocatePointTableEmissionTables(EfxPointTableNodeResource *o, s32 relocationDelta)
{
    u8 *p;
    s32 i;
    EfxNodeResource_RelocateCommonTables(&o->base, relocationDelta);
    Curve_RelocateVectorTables(&o->rotation, relocationDelta);
    Curve_RelocateVectorTables(&o->scale, relocationDelta);
    Curve_RelocateChannelTables(&o->tableSelector, relocationDelta);
    i = 0;
    p = o->pointTableNumbers;
    goto c;
bl:
    if (p[i] != 0) {
        o->pointTables[i] = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x54, p[i]);
    } else {
        o->pointTables[i] = 0;
    }
    i++;
c:
    if (i < 0x20) goto bl;
    return (u8 *)(o + 1);
}
