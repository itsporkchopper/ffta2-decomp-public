#include "efx_packed_resource.h"
#include "efx_transform_attachment.h"
#include "efx_resource_relocation_scratch.h"

extern void MI_CpuCopy8(void *src, void *dst, s32 n);

u8 *EfxTransformResource_Copy(EfxPackedResourceHeader *source, s32 sizeBytes)
{
    EfxTransformResourcePrefix *previousResource;
    EfxTransformResourcePrefix *resource;
    u32 resourceIndex;
    u8 *payload;
    EfxTransformResourceTableView *tableState = gEfxCurrentTransformResourceTableSlot;
    resourceIndex = source->resourceId;
    previousResource = tableState->resources[resourceIndex & 0xff];
    resource = EfxTransformResource_Allocate(resourceIndex & 0xff, (u8)source->kindSelector, sizeBytes);
    if (resource == 0) return 0;
    MI_CpuCopy8(source + 1, resource, sizeBytes);
    EfxTransformResource_Relocate(resource,
        (s32)((u32)resource + gEfxResourceRelocationBaseScratch.relocationBase));
    payload = (u8 *)(source + 1);
    if (previousResource != 0) EfxTransform_ReplaceResourceReferences(previousResource, resource);
    return payload + sizeBytes;
}
