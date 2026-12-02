#ifndef FFTA2_GRAPHICS_TRANSFER_QUEUE_H
#define FFTA2_GRAPHICS_TRANSFER_QUEUE_H

#include "assert_size.h"
#include "types.h"

typedef struct GraphicsTransferEntry {
    u32 sourceAddress;
    u32 destination;
    u32 byteCount;
    u8 dispatchIndex : 6;
    u8 freeSource : 1;
    u8 unk_0c_7 : 1;
    u8 unk_0d[3];
} GraphicsTransferEntry;
SYSTEM_DATA_ASSERT_SIZE(GraphicsTransferEntry, 0x10);

typedef struct GraphicsTransferRing {
    GraphicsTransferEntry entries[0x80];
    u32 pendingByteCount;
    u8 capacity;
    u8 readIndex;
    u8 writeIndex;
    u8 entryCount;
} GraphicsTransferRing;
SYSTEM_DATA_ASSERT_SIZE(GraphicsTransferRing, 0x808);

typedef struct GraphicsBg3InverseAffineMatrixFx12 {
    union {
        s32 elementsFx12[4];
        struct {
            s32 paFx12;
            s32 pbFx12;
            s32 pcFx12;
            s32 pdFx12;
        };
    };
} GraphicsBg3InverseAffineMatrixFx12;
SYSTEM_DATA_ASSERT_SIZE(GraphicsBg3InverseAffineMatrixFx12, 0x10);

typedef struct GraphicsTransferState {
    GraphicsTransferRing normalRing;
    GraphicsTransferRing priorityRing;
    u32 deferredFreeAddresses[0x80];
    u16 deferredFreeCount;
    u8 affineUpdatePending;
    u8 unk_1213;
    GraphicsBg3InverseAffineMatrixFx12 affineMatrix;
    s16 affineCenterX;
    s16 affineCenterY;
    s16 affineOriginX;
    s16 affineOriginY;
} GraphicsTransferState;
SYSTEM_DATA_ASSERT_SIZE(GraphicsTransferState, 0x122c);

typedef struct GraphicsTransferControl {
    GraphicsTransferState *state;
    u32 immediateMode;
} GraphicsTransferControl;
SYSTEM_DATA_ASSERT_SIZE(GraphicsTransferControl, 8);

extern GraphicsTransferControl gGraphicsTransferState;

BOOL GraphicsTransferQueue_Submit(GraphicsTransferRing *ring, u32 transferKind, u32 destination,
                                  u32 sourceBuffer, u32 byteCount, u32 freeSourceBuffer);
void GraphicsTransfer_ExecuteEntry(GraphicsTransferEntry *entry);
void GraphicsTransferQueue_Reset(GraphicsTransferRing *ring);
BOOL GraphicsTransferQueue_IsFull(GraphicsTransferRing *ring);
GraphicsTransferEntry *GraphicsTransferQueue_GetReadEntry(GraphicsTransferRing *ring);
GraphicsTransferEntry *GraphicsTransferQueue_GetWriteEntry(GraphicsTransferRing *ring);
u32 GraphicsTransferQueue_CommitWrite(GraphicsTransferRing *ring);
u32 GraphicsTransferQueue_PopReadEntry(GraphicsTransferRing *ring);

void Graphics_QueueBg3AffineUpdate(GraphicsBg3InverseAffineMatrixFx12 affineMatrix,
                                  s16 centerX, s16 centerY, s16 originX, s16 originY);

#endif
