#include "types.h"
#include "efx_node.h"

extern void *EfxNodeResource_RelocateCommonTables(EfxNodeResource *nodeResource, s32 relocationDelta);

u8 *EfxNodeResource_RelocateSingleDirectionEmissionTables(EfxNodeResource *nodeResource, s32 relocationDelta)
{
    EfxNodeResource_RelocateCommonTables(nodeResource, relocationDelta);
    return (u8 *)(nodeResource + 1);
}
