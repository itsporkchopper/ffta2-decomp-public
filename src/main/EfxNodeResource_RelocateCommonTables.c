#include "types.h"
#include "efx_node.h"

extern void Curve_RelocateLinearChannelTables(void *, s32);
extern void Curve_RelocateChannelTables(void *, s32);
extern void Curve_RelocateVectorTables(void *, s32);
extern void Curve_RelocateColorTables(void *, s32);

void *EfxNodeResource_RelocateCommonTables(EfxNodeResource *nodeResource, s32 relocationDelta)
{
    Curve_RelocateLinearChannelTables(&nodeResource->emissionCount, relocationDelta);
    Curve_RelocateLinearChannelTables(&nodeResource->emissionInterval, relocationDelta);
    Curve_RelocateLinearChannelTables(&nodeResource->elementLifetime, relocationDelta);
    Curve_RelocateChannelTables(&nodeResource->elementMotionValue0, relocationDelta);
    Curve_RelocateChannelTables(&nodeResource->elementMotionValue1, relocationDelta);
    Curve_RelocateChannelTables(&nodeResource->elementMotionValue2, relocationDelta);
    Curve_RelocateChannelTables(&nodeResource->emissionSpeed, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->emissionPosition, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->emissionRotation, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->positionDeltaStep, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->positionDeltaStepChange, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->baseRotation, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->rotationStep, relocationDelta);
    Curve_RelocateVectorTables(&nodeResource->baseScale, relocationDelta);
    Curve_RelocateColorTables(&nodeResource->colorModulation, relocationDelta);
    return nodeResource + 1;
}
