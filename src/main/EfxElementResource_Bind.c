#include "efx_packed_resource.h"
#include "efx_resource_relocation_scratch.h"
#include "efx_element.h"


u8 *EfxElementResource_Bind(EfxPackedResourceHeader *packedRecord, s32 payloadBytes)
{
    u32 id = packedRecord->resourceId;
    s32 kindValue = packedRecord->kindSelector;
    EfxElementResource *resource = (EfxElementResource *)(packedRecord + 1);
    resource->kind = kindValue;
    resource->id = id;
    gEfxCurrentElementResourceTableSlot->resources[id] = resource;
    EfxElementResource_RelocateByKind(resource, (s32)((u32)resource + gEfxResourceRelocationBaseScratch.relocationBase));
    return (u8 *)(packedRecord + 1) + payloadBytes;
}
