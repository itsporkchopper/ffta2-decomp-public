#include "types.h"

typedef struct G { u8 **resourceTable; } G;
typedef struct Sr { u16 resourceId; s8 kindSelector; u8 pad; u8 payload[1]; } Sr;
extern G *gEfxCurrentNodeResourceTableSlot;
extern u8 *gEfxResourceRelocationBaseScratch;
extern u8 *EfxNodeResource_Allocate(u32 idx, u8 b, s32 size);
extern void MI_CpuCopy8(u8 *src, u8 *dst, s32 n);
extern void EfxNodeResource_RelocateByKind(u8 *a, u8 *b);
extern void EfxNode_ReplaceResourcePointers(u8 *a, u8 *b);

u8 *EfxNodeResource_Copy(Sr *packedRecord, s32 payloadBytes)
{
    u8 *old = gEfxCurrentNodeResourceTableSlot->resourceTable[packedRecord->resourceId];
    u8 *payload;
    u8 *resource = EfxNodeResource_Allocate(packedRecord->resourceId, packedRecord->kindSelector, payloadBytes);
    if (resource == 0) return 0;
    MI_CpuCopy8(packedRecord->payload, resource, payloadBytes);
    EfxNodeResource_RelocateByKind(resource, resource + (u32)gEfxResourceRelocationBaseScratch);
    payload = packedRecord->payload;
    if (old != 0) EfxNode_ReplaceResourcePointers(old, resource);
    return payload + payloadBytes;
}
