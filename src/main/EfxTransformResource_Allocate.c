#include "types.h"

extern void Mem_FreeAny(void *p);
extern u8 *Mem_AllocByCategory(s32 a, s32 b);

typedef struct { u8 **resources; } G;
extern G *gEfxCurrentTransformResourceTableSlot;

u8 *EfxTransformResource_Allocate(s32 resourceIndex, u8 kind, s32 sizeBytes)
{
    u8 *resource;
    G *tableState;
    if (resourceIndex != 0) {
        if (gEfxCurrentTransformResourceTableSlot->resources[resourceIndex] != 0) {
            Mem_FreeAny(gEfxCurrentTransformResourceTableSlot->resources[resourceIndex]);
            gEfxCurrentTransformResourceTableSlot->resources[resourceIndex] = 0;
        }
        goto alloc;
    } else {
        resourceIndex = 1;
        tableState = gEfxCurrentTransformResourceTableSlot;
        goto cond;
    body:
        if (tableState->resources[resourceIndex] != 0) goto inc;
    alloc:
        resource = Mem_AllocByCategory(sizeBytes, 0);
        if (resource == 0) return 0;
        resource[0x9e] = kind;
        *(u16 *)(resource + 0x9c) = resourceIndex;
        gEfxCurrentTransformResourceTableSlot->resources[resourceIndex] = resource;
        return resource;
    inc:
        resourceIndex++;
    cond:
        if (resourceIndex < 0x20) goto body;
        return 0;
    }
}
