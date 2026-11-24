#include "types.h"

extern void Mem_FreeAny(void *p);
extern u8 *Mem_AllocByCategory(s32 a, s32 b);

typedef struct { u8 **resources; } G;
extern G *data_02128b64;

u8 *EfxTransformResource_Allocate(s32 resourceIndex, u8 kind, s32 sizeBytes)
{
    u8 *resource;
    G *tableState;
    if (resourceIndex != 0) {
        if (data_02128b64->resources[resourceIndex] != 0) {
            Mem_FreeAny(data_02128b64->resources[resourceIndex]);
            data_02128b64->resources[resourceIndex] = 0;
        }
        goto alloc;
    } else {
        resourceIndex = 1;
        tableState = data_02128b64;
        goto cond;
    body:
        if (tableState->resources[resourceIndex] != 0) goto inc;
    alloc:
        resource = Mem_AllocByCategory(sizeBytes, 0);
        if (resource == 0) return 0;
        resource[0x9e] = kind;
        *(u16 *)(resource + 0x9c) = resourceIndex;
        data_02128b64->resources[resourceIndex] = resource;
        return resource;
    inc:
        resourceIndex++;
    cond:
        if (resourceIndex < 0x20) goto body;
        return 0;
    }
}
