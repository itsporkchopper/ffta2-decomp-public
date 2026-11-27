#include "types.h"

typedef struct G { u8 **resourceTable; } G;
typedef struct R { u8 pad[0x220]; u16 id; s8 kindSelector; } R;
typedef struct Sr { u16 resourceId; s8 kindSelector; u8 pad; R payload; } Sr;
extern G *gEfxCurrentNodeResourceTableSlot;
extern u8 *gEfxResourceRelocationBaseScratch;
extern void EfxNodeResource_RelocateByKind(u8 *a, u8 *b);

u8 *EfxNodeResource_Bind(Sr *packedRecord, s32 payloadBytes)
{
    u16 resourceId = packedRecord->resourceId;
    R *resource = &packedRecord->payload;
    resource->kindSelector = packedRecord->kindSelector;
    resource->id = resourceId;
    gEfxCurrentNodeResourceTableSlot->resourceTable[resourceId] = (u8 *)resource;
    EfxNodeResource_RelocateByKind((u8 *)resource, (u8 *)resource + (u32)gEfxResourceRelocationBaseScratch);
    return (u8 *)&packedRecord->payload + payloadBytes;
}
