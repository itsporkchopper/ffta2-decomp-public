#include "oam_sprite.h"

typedef struct {
    u8 partCount;
    u8 pad[3];
    OamSpritePart *parts;
} EfxOamSpriteFrameView;

typedef struct EfxOamSpriteResourcePayloadView {
    u32 pad[4];
    u8 frameCount;
    u8 pad1[3];
    EfxOamSpriteFrameView *frames;
    u32 graphicsByteCount;
    u8 *graphicsStagingBuffer;
    s32 graphicsDestinationAddress;
} EfxOamSpriteResourcePayloadView;

extern void Efx_ReleaseOamSpriteResourcePayload(EfxOamSpriteResourcePayloadView *resource);
extern void MI_CpuCopy8(u8 *source, void *destination, u32 byteCount);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void *Mem_AllocByCategory(u32 allocationByteCount, u32 allocationCategory);
extern void *Mem_AllocSigned(s32 heapId, u32 signedByteCount);
extern s32 Heap_AllocById(s32 heapId, u32 byteCount);
extern void TransferQueue_PushAndFree(s32 transferKind, s32 destinationAddress, u8 *sourceBuffer, u32 byteCount);
s32 gEfxOamSpriteGraphicsHeapSelector = 4;

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
u8 *Efx_ReadOamSpriteResourcePayload(EfxOamSpriteResourcePayloadView *resource, u8 *payload)
{
    u32 partPrefixByteCount;
    s32 frameIndex;
    s32 partIndex;
    EfxOamSpriteFrameView *frames;
    u8 *payloadCursor;
    EfxOamSpriteFrameView *frame;
    u8 *decodedPart;
    u32 graphicsByteCount;
    Efx_ReleaseOamSpriteResourcePayload(resource);
    MI_CpuCopy8(payload, &resource->frameCount, 1);
    payloadCursor = payload + 1;
    resource->frames = Mem_AllocByCategory(resource->frameCount << 3, 0);
    MI_CpuFill8(resource->frames, 0, resource->frameCount << 3);
    frameIndex = 0;
    partPrefixByteCount = 10;
    goto icond;
ibody:
    {
        frames = resource->frames;
        frame = (EfxOamSpriteFrameView *)((u8 *)frames + (frameIndex << 3));
        MI_CpuCopy8(payloadCursor, frame, 1);
        payloadCursor++;
        {
            OamSpritePart *partStorage = Mem_AllocByCategory(*((u8 *)frames + (frameIndex << 3)) << 4, 0);
            frame->parts = partStorage;
            MI_CpuFill8(partStorage, 0, *((u8 *)frames + (frameIndex << 3)) << 4);
        }
        partIndex = 0;
        goto jcond;
    jbody:
        {
            decodedPart = (u8 *)&frame->parts[partIndex];
            MI_CpuCopy8(payloadCursor, decodedPart, partPrefixByteCount);
            MI_CpuCopy8(payloadCursor + 11, decodedPart + 10, 3);
            MI_CpuCopy8(payloadCursor + 15, decodedPart + 13, 3);
            payloadCursor += 0x14;
            partIndex++;
        }
    jcond:
        if (partIndex < frame->partCount) goto jbody;
    }
    frameIndex++;
icond:
    if (frameIndex < resource->frameCount) goto ibody;
    MI_CpuCopy8(payloadCursor, &resource->graphicsByteCount, 4);
    payloadCursor += 4;
    resource->graphicsStagingBuffer = Mem_AllocSigned(5, resource->graphicsByteCount);
    MI_CpuCopy8(payloadCursor, resource->graphicsStagingBuffer, resource->graphicsByteCount);
    graphicsByteCount = resource->graphicsByteCount;
    if (gEfxOamSpriteGraphicsHeapSelector == 4) {
        resource->graphicsDestinationAddress = Heap_AllocById(4, graphicsByteCount);
        TransferQueue_PushAndFree(0x13, resource->graphicsDestinationAddress, resource->graphicsStagingBuffer, resource->graphicsByteCount);
        resource->graphicsStagingBuffer = 0;
    } else {
        resource->graphicsDestinationAddress = Heap_AllocById(6, graphicsByteCount);
        TransferQueue_PushAndFree(0x21, resource->graphicsDestinationAddress, resource->graphicsStagingBuffer, resource->graphicsByteCount);
        resource->graphicsStagingBuffer = 0;
    }
    return payloadCursor + graphicsByteCount;
}
