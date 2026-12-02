#include "graphics_transfer_queue.h"

extern GraphicsTransferEntry *GraphicsTransferQueue_GetReadEntry(GraphicsTransferRing *ring);
extern void G2x_SetBGyAffine_(s32 *out, s32 *matrix, s32 centerX, s32 centerY, s32 originX, s32 originY);
#define VCOUNT (*(volatile u16 *)0x4000006)
#pragma opt_lifetimes off
void GraphicsTransferQueue_ProcessVBlank(void)
{
    s32 scanline;
    GraphicsTransferEntry *entry;
    GraphicsTransferRing *readQueue;
    GraphicsTransferState *transferState;
    transferState = gGraphicsTransferState.state;
    if (transferState == 0) {
        return;
    }
    readQueue = &transferState->priorityRing;
    scanline = VCOUNT;
    if (scanline < 0xbf) {
        return;
    }
    if (readQueue->entryCount != 0) {
        entry = GraphicsTransferQueue_GetReadEntry(readQueue);
        goto cond1;
body1:
        if (entry->byteCount != 0) {
            GraphicsTransfer_ExecuteEntry(entry);
        }
        readQueue->pendingByteCount -= entry->byteCount;
        entry = GraphicsTransferQueue_GetReadEntry(readQueue);
        scanline = VCOUNT;
        if (scanline > 0xd1) {
            return;
        }
        if (scanline < 0xbf) {
            return;
        }
cond1:
        if (GraphicsTransferQueue_PopReadEntry(readQueue) != 0) goto body1;
    }
    if (transferState->normalRing.entryCount != 0) {
        entry = GraphicsTransferQueue_GetReadEntry(&transferState->normalRing);
        goto cond2;
body2:
        if (entry->byteCount != 0) {
            GraphicsTransfer_ExecuteEntry(entry);
        }
        transferState->normalRing.pendingByteCount -= entry->byteCount;
        if (entry->freeSource == 1) {
            gGraphicsTransferState.state->deferredFreeAddresses[gGraphicsTransferState.state->deferredFreeCount] = entry->sourceAddress;
            gGraphicsTransferState.state->deferredFreeCount++;
        }
        entry = GraphicsTransferQueue_GetReadEntry(&transferState->normalRing);
        scanline = VCOUNT;
        if (scanline > 0xd1) {
            return;
        }
        if (scanline < 0xbf) {
            return;
        }
cond2:
        if (GraphicsTransferQueue_PopReadEntry(&transferState->normalRing) != 0) goto body2;
    }
    transferState = gGraphicsTransferState.state;
    if (transferState->affineUpdatePending != 1) {
        return;
    }
    G2x_SetBGyAffine_((s32 *)0x4000030, transferState->affineMatrix.elementsFx12,
                     transferState->affineCenterX, transferState->affineCenterY,
                     transferState->affineOriginX, transferState->affineOriginY);
    gGraphicsTransferState.state->affineUpdatePending = 0;
}
