#include "types.h"

typedef struct {
    u32 pad[4];
    u8 frameCount;
    u8 pad1[3];
    u8 *frames;
    u32 graphicsByteCount;
    u32 graphicsStagingBuffer;
    s32 graphicsDestinationAddress;
} EfxOamSpriteResourceView;

extern void Efx_ReleaseOamSpriteEntryBuffer(u8 *frame);
extern void Mem_FreeAny(u8 *ptr);
extern void Mem_FreeThunk(u32 ptr);
extern void Heap_FreeById(s32 heapIndex, s32 *address);

#pragma opt_strength_reduction off
void Efx_ReleaseOamSpriteResourcePayload(EfxOamSpriteResourceView *resource)
{
    if (resource->frames != 0) {
        s32 i = 0;
        goto cond;
    body:
        Efx_ReleaseOamSpriteEntryBuffer(resource->frames + i * 8);
        i++;
    cond:
        if (i < resource->frameCount) goto body;
        Mem_FreeAny(resource->frames);
        resource->frames = 0;
    }
    resource->frameCount = 0;
    if (resource->graphicsStagingBuffer != 0) {
        Mem_FreeThunk(resource->graphicsStagingBuffer);
        resource->graphicsStagingBuffer = 0;
    }
    resource->graphicsByteCount = 0;
    if (resource->graphicsDestinationAddress != -1) {
        Heap_FreeById(4, &resource->graphicsDestinationAddress);
    }
}
