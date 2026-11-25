#include "types.h"

extern void EfxTransformResource_Relocate(void *a, void *b);

typedef struct { u8 **resources; } G;
extern G *gEfxCurrentTransformResourceTableSlot;
extern s32 data_027e1368;

u8 *EfxTransformResource_Bind(u8 *source, s32 sizeBytes)
{
    u8 *resource = source + 4;
    u32 resourceIndex = *(u16 *)source & 0xff;
    resource[0x9e] = ((s8 *)source)[2];
    *(u16 *)(resource + 0x9c) = resourceIndex;
    gEfxCurrentTransformResourceTableSlot->resources[resourceIndex] = resource;
    EfxTransformResource_Relocate(resource, resource + data_027e1368);
    return source + 4 + sizeBytes;
}
