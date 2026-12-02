#ifndef EFX_PACKED_RESOURCE_H
#define EFX_PACKED_RESOURCE_H

#include "types.h"

typedef struct {
    u16 chunkClass;
    u16 commandId;
    u32 relocationBase;
    u8 payload[];
} EfxResourceChunkHeader;
typedef char EfxResourceChunkHeaderSizeCheck[(sizeof(EfxResourceChunkHeader) == 8) ? 1 : -1];

typedef struct {
    u16 resourceId;
    s8 kindSelector;
    u8 reserved;
} EfxPackedResourceHeader;
typedef char EfxPackedResourceHeaderSizeCheck[(sizeof(EfxPackedResourceHeader) == 4) ? 1 : -1];

s32 Efx_ParseResource(u8 *resourceData, s32 sizeBytes);
void Efx_ParseResourceChunk(EfxResourceChunkHeader *chunk, s32 chunkBytes);
void Efx_ParseResourceCommand(EfxResourceChunkHeader *chunk, s32 chunkBytes);
void Efx_IgnoreResourceCommand(u8 *unusedPayload);
u8 *EfxNode_ProcessClearCommand(u8 *payload);
u8 *EfxNodeResource_Bind(EfxPackedResourceHeader *record, s32 payloadBytes);
u8 *EfxNodeResource_Copy(EfxPackedResourceHeader *record, s32 payloadBytes);
u8 *EfxElementResource_Bind(EfxPackedResourceHeader *record, s32 payloadBytes);
u8 *EfxElementResource_Copy(EfxPackedResourceHeader *record, s32 payloadBytes);
u8 *EfxTransformResource_Bind(EfxPackedResourceHeader *record, s32 payloadBytes);
u8 *EfxTransformResource_Copy(EfxPackedResourceHeader *record, s32 payloadBytes);

#endif
