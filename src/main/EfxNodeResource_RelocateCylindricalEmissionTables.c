#include "types.h"
#include "efx_node.h"

extern void *EfxNodeResource_RelocateCommonTables(EfxNodeResource *nodeResource, s32 relocationDelta);
extern void Curve_RelocateChannelTables(void *channel, s32 k);
extern void Curve_RelocateVectorTables(void *vectorCurveGroup, s32 relocationDelta);

void *EfxNodeResource_RelocateCylindricalEmissionTables(EfxCylindricalNodeResource *nodeResource, s32 relocationDelta)
{
    EfxNodeResource_RelocateCommonTables(&nodeResource->base, relocationDelta);
    Curve_RelocateChannelTables(&nodeResource->baseRadius, relocationDelta);
    Curve_RelocateChannelTables(&nodeResource->radius, relocationDelta);
    Curve_RelocateChannelTables(&nodeResource->yRotationRange, relocationDelta);
    Curve_RelocateChannelTables(&nodeResource->axialOffset, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->positionRotation, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->scale, relocationDelta);
    return nodeResource + 1;
}
