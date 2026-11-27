#include "types.h"

extern u8 *EfxTransformResource_Allocate(s32 idx, u8 mode, s32 size);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern void EfxTransformResource_Relocate(void *a, void *b);
extern void EfxTransform_ReplaceResourceReferences(void *a, void *b);

typedef struct { u8 **resources; } G;
extern G *gEfxCurrentTransformResourceTableSlot;
extern s32 gEfxResourceRelocationBaseScratch;

u8 *EfxTransformResource_Copy(u8 *source, s32 sizeBytes)
{
    u8 *previousResource;
    u8 *resource;
    u32 resourceIndex;
    u8 *payload;
    G *tableState = gEfxCurrentTransformResourceTableSlot;
    resourceIndex = *(u16 *)source;
    previousResource = tableState->resources[resourceIndex & 0xff];
    resource = EfxTransformResource_Allocate(resourceIndex & 0xff, source[2], sizeBytes);
    if (resource == 0) return 0;
    MI_CpuCopy8(source + 4, resource, sizeBytes);
    EfxTransformResource_Relocate(resource, resource + gEfxResourceRelocationBaseScratch);
    payload = source + 4;
    if (previousResource != 0) EfxTransform_ReplaceResourceReferences(previousResource, resource);
    return payload + sizeBytes;
}
