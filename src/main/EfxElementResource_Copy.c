#include "efx_packed_resource.h"
#include "efx_resource_relocation_scratch.h"
#include "efx_element.h"
extern void MI_CpuCopy8(void *src, void *dst, s32 n);

u8 *EfxElementResource_Copy(EfxPackedResourceHeader *packedRecord, s32 payloadBytes)
{
    u16 kindValue = packedRecord->kindSelector;
    u32 id = packedRecord->resourceId;
    EfxElementResource *resource;
    s32 copyBytes = payloadBytes;
    resource = EfxElementResource_Allocate(id, (s16)kindValue, copyBytes);
    if (resource == 0) return 0;
    MI_CpuCopy8(packedRecord + 1, resource, copyBytes);
    EfxElementResource_RelocateByKind(resource, (s32)((u32)resource + gEfxResourceRelocationBaseScratch.relocationBase));
    return (u8 *)(packedRecord + 1) + copyBytes;
}
