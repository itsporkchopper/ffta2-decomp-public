#include "types.h"
typedef struct {
    u32 argument0;
    u32 argument1;
    u32 byteCount;
    u8 dispatchIndex : 6;
    u8 flag : 1;
    u8 pad[3];
} GraphicsTransferEntryView;
typedef struct {
    GraphicsTransferEntryView entries[0x80];
    u32 pendingByteCount;
    u8 size;
    u8 head;
    u8 tail;
    u8 entryCount;
} GraphicsTransferRingView;
typedef struct {
    GraphicsTransferRingView ra;
    GraphicsTransferRingView rb;
    u32 deferredFreeValues[0x80];
    u16 deferredFreeCount;
    u8 affineUpdatePending;
    u8 pad1;
    u8 affineMatrixStorage[0x10];
    s16 s24;
    s16 s26;
    s16 s28;
    s16 s2a;
} GraphicsTransferStateView;
extern GraphicsTransferStateView *gGraphicsTransferState;
extern GraphicsTransferEntryView *GraphicsTransferQueue_GetReadEntry(GraphicsTransferRingView *r);
extern s32 GraphicsTransferQueue_PopReadEntry(GraphicsTransferRingView *r);
extern void GraphicsTransfer_ExecuteEntry(GraphicsTransferEntryView *e);
extern void G2x_SetBGyAffine_(u32 a, void *b, s32 c, s32 d, s32 e, s32 f);
#define VCOUNT (*(volatile u16 *)0x4000006)
#pragma opt_lifetimes off
void GraphicsTransferQueue_ProcessVBlank(void)
{
    s32 scanline;
    GraphicsTransferEntryView *entry;
    GraphicsTransferRingView *readQueue;
    GraphicsTransferStateView *transferState;
    transferState = gGraphicsTransferState;
    if (transferState == 0) {
        return;
    }
    readQueue = &transferState->rb;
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
    if (transferState->ra.entryCount != 0) {
        entry = GraphicsTransferQueue_GetReadEntry(&transferState->ra);
        goto cond2;
body2:
        if (entry->byteCount != 0) {
            GraphicsTransfer_ExecuteEntry(entry);
        }
        transferState->ra.pendingByteCount -= entry->byteCount;
        if (entry->flag == 1) {
            gGraphicsTransferState->deferredFreeValues[gGraphicsTransferState->deferredFreeCount] = entry->argument0;
            gGraphicsTransferState->deferredFreeCount++;
        }
        entry = GraphicsTransferQueue_GetReadEntry(&transferState->ra);
        scanline = VCOUNT;
        if (scanline > 0xd1) {
            return;
        }
        if (scanline < 0xbf) {
            return;
        }
cond2:
        if (GraphicsTransferQueue_PopReadEntry(&transferState->ra) != 0) goto body2;
    }
    transferState = gGraphicsTransferState;
    if (transferState->affineUpdatePending != 1) {
        return;
    }
    G2x_SetBGyAffine_(0x4000030, transferState->affineMatrixStorage, transferState->s24, transferState->s26, transferState->s28, transferState->s2a);
    gGraphicsTransferState->affineUpdatePending = 0;
}
