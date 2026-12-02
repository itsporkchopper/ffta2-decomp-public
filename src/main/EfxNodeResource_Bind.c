#include "efx_packed_resource.h"
#include "efx_resource_relocation_scratch.h"
#include "efx_node.h"


u8 *EfxNodeResource_Bind(EfxPackedResourceHeader *packedRecord, s32 payloadBytes)
{
    u16 resourceId = packedRecord->resourceId;
    EfxNodeResource *resource = (EfxNodeResource *)(packedRecord + 1);
    resource->emitterKind = packedRecord->kindSelector;
    resource->id = resourceId;
    gEfxCurrentNodeResourceTableSlot->resources[resourceId] = resource;
    EfxNodeResource_RelocateByKind(resource, (s32)((u32)resource + gEfxResourceRelocationBaseScratch.relocationBase));
    return (u8 *)(packedRecord + 1) + payloadBytes;
}
