#include "efx_transform_attachment.h"

extern void Mem_FreeAny(void *ptr);

void EfxTransformResource_ClearTable(void)
{
    s32 i;
    if (gEfxCurrentTransformResourceTableSlot->resources == 0) return;
    i = 0;
    goto cond;
body:
    if (gEfxCurrentTransformResourceTableSlot->resources[i] != 0) {
        Mem_FreeAny(gEfxCurrentTransformResourceTableSlot->resources[i]);
        gEfxCurrentTransformResourceTableSlot->resources[i] = 0;
    }
    i++;
cond:
    if (i < EFX_TRANSFORM_RESOURCE_COUNT) goto body;
}
