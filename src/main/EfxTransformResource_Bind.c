#include "efx_packed_resource.h"
#include "efx_transform_attachment.h"
#include "efx_resource_relocation_scratch.h"

u8 *EfxTransformResource_Bind(EfxPackedResourceHeader *source, s32 sizeBytes)
{
    EfxTransformResourcePrefix *resource = (EfxTransformResourcePrefix *)(source + 1);
    u32 resourceIndex = source->resourceId & 0xff;
    resource->pathKind = source->kindSelector;
    resource->resourceId = resourceIndex;
    gEfxCurrentTransformResourceTableSlot->resources[resourceIndex] = resource;
    EfxTransformResource_Relocate(resource,
        (s32)((u32)resource + gEfxResourceRelocationBaseScratch.relocationBase));
    return (u8 *)(source + 1) + sizeBytes;
}
