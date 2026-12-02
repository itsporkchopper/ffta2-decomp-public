#include "types.h"
#include "efx_node.h"

extern void *EfxNodeResource_RelocateCommonTables(EfxNodeResource *nodeResource, s32 relocationDelta);
extern void Curve_RelocateVectorTables(void *vectorCurveGroup, s32 relocationDelta);
extern void Curve_RelocateChannelTables(void *channel, s32 k);
extern void Curve_RelocateLinearChannelTables(void *channel, s32 k);

u8 *EfxNodeResource_RelocateDiscreteRadialEmissionTables(EfxDiscreteRadialNodeResource *nodeResource, s32 relocationDelta)
{
    EfxNodeResource_RelocateCommonTables(&nodeResource->base, relocationDelta);
    Curve_RelocateChannelTables(&nodeResource->radius, relocationDelta);
    Curve_RelocateLinearChannelTables(&nodeResource->stepCount, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->rotation, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->scale, relocationDelta);
    return (u8 *)(nodeResource + 1);
}
