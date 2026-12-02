#include "efx_transform_attachment.h"

extern void *Mem_AllocByCategory(s32 signedSize, s32 category);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void EfxTransformResource_InitTable(void)
{
    s32 tableSizeBytes = EFX_TRANSFORM_RESOURCE_COUNT * sizeof(*gEfxCurrentTransformResourceTableSlot->resources);

    gEfxCurrentTransformResourceTableSlot->resources = Mem_AllocByCategory(tableSizeBytes, 0);
    MI_CpuFill8(gEfxCurrentTransformResourceTableSlot->resources, 0, tableSizeBytes);
}
