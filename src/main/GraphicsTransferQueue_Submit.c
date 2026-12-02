#include "graphics_transfer_queue.h"

extern GraphicsTransferEntry *GraphicsTransferQueue_GetWriteEntry(GraphicsTransferRing *);
extern void Mem_FreeAny(u32);
BOOL GraphicsTransferQueue_Submit(GraphicsTransferRing *ring, u32 transferKind, u32 destination, u32 sourceBuffer, u32 byteCount, u32 freeSourceBuffer)
{
    if (byteCount == 0) return 0;
    if (gGraphicsTransferState.immediateMode != 0) {
        GraphicsTransferEntry immediateEntry;
        immediateEntry.sourceAddress = sourceBuffer;
        immediateEntry.destination = destination;
        immediateEntry.byteCount = byteCount;
        immediateEntry.dispatchIndex = (u8)transferKind;
        GraphicsTransfer_ExecuteEntry(&immediateEntry);
        if (freeSourceBuffer != 0) Mem_FreeAny(sourceBuffer);
        return 1;
    } else {
        GraphicsTransferEntry *entry;
        if (GraphicsTransferQueue_IsFull(ring) == 0) {
            entry = GraphicsTransferQueue_GetWriteEntry(ring);
            entry->dispatchIndex = (u8)transferKind;
            entry->sourceAddress = sourceBuffer;
            entry->destination = destination;
            entry->byteCount = byteCount;
            entry->freeSource = (freeSourceBuffer != 0);
            GraphicsTransferQueue_CommitWrite(ring);
            ring->pendingByteCount = ring->pendingByteCount + entry->byteCount;
            return 1;
        }
        if (freeSourceBuffer != 0) Mem_FreeAny(sourceBuffer);
        return 0;
    }
}
