#include "efx_packed_resource.h"
#include "efx_resource_relocation_scratch.h"
#include "efx_node.h"

extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern void EfxNode_ReplaceResourcePointers(void *oldResource, void *newResource);

u8 *EfxNodeResource_Copy(EfxPackedResourceHeader *packedRecord, s32 payloadBytes)
{
    EfxNodeResource *oldResource = gEfxCurrentNodeResourceTableSlot->resources[packedRecord->resourceId];
    u8 *payload;
    EfxNodeResource *resource = EfxNodeResource_Allocate(packedRecord->resourceId, (u8)packedRecord->kindSelector, payloadBytes);
    if (resource == 0) return 0;
    MI_CpuCopy8(packedRecord + 1, resource, payloadBytes);
    EfxNodeResource_RelocateByKind(resource, (s32)((u32)resource + gEfxResourceRelocationBaseScratch.relocationBase));
    payload = (u8 *)(packedRecord + 1);
    if (oldResource != 0) EfxNode_ReplaceResourcePointers(oldResource, resource);
    return payload + payloadBytes;
}
