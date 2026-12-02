#include "types.h"
#include "efx_node.h"

extern void *EfxNodeResource_RelocateCommonTables(EfxNodeResource *nodeResource, s32 relocationDelta);
extern u8 *EfxNodeResource_RelocateSingleDirectionEmissionTables(EfxNodeResource *nodeResource, s32 relocationDelta);
extern void *EfxNodeResource_RelocatePlanarRadialEmissionTables(EfxPlanarRadialNodeResource *nodeResource, s32 relocationDelta);
extern u8 *EfxNodeResource_RelocateSpatialRadialEmissionTables(EfxSpatialRadialNodeResource *nodeResource, s32 relocationDelta);
extern void *EfxNodeResource_RelocateBoxEmissionTables(EfxBoxNodeResource *nodeResource, s32 relocationDelta);
extern void *EfxNodeResource_RelocateCylindricalEmissionTables(EfxCylindricalNodeResource *nodeResource, s32 relocationDelta);
extern void *EfxNodeResource_RelocateRandomAngleRadialEmissionTables(EfxRandomAngleRadialNodeResource *nodeResource, s32 relocationDelta);
extern u8 *EfxNodeResource_RelocateDiscreteRadialEmissionTables(EfxDiscreteRadialNodeResource *nodeResource, s32 relocationDelta);
extern u8 *EfxNodeResource_RelocatePointTableEmissionTables(EfxPointTableNodeResource *nodeResource, s32 relocationDelta);

void EfxNodeResource_RelocateByKind(EfxNodeResource *nodeResource, s32 relocationDelta)
{
    switch (nodeResource->emitterKind) {
    case 0: EfxNodeResource_RelocateCommonTables(nodeResource, relocationDelta); break;
    case 1: EfxNodeResource_RelocateSingleDirectionEmissionTables(nodeResource, relocationDelta); break;
    case 2: EfxNodeResource_RelocatePlanarRadialEmissionTables((EfxPlanarRadialNodeResource *)nodeResource, relocationDelta); break;
    case 3: EfxNodeResource_RelocateSpatialRadialEmissionTables((EfxSpatialRadialNodeResource *)nodeResource, relocationDelta); break;
    case 4: EfxNodeResource_RelocateBoxEmissionTables((EfxBoxNodeResource *)nodeResource, relocationDelta); break;
    case 5: EfxNodeResource_RelocateCylindricalEmissionTables((EfxCylindricalNodeResource *)nodeResource, relocationDelta); break;
    case 6: EfxNodeResource_RelocateRandomAngleRadialEmissionTables((EfxRandomAngleRadialNodeResource *)nodeResource, relocationDelta); break;
    case 7: EfxNodeResource_RelocateDiscreteRadialEmissionTables((EfxDiscreteRadialNodeResource *)nodeResource, relocationDelta); break;
    case 8: EfxNodeResource_RelocatePointTableEmissionTables((EfxPointTableNodeResource *)nodeResource, relocationDelta); break;
    }
}
