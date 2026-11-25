#include "types.h"
extern void TransferQueue_PushAndFree(u32, u32, u32, u32);
extern void TransferQueue_Push(u32, u32, u32, u32);
void GraphicsTransfer_QueueBuffer(u32 source, u32 destination, u32 byteCount, u32 freeSource) {
    if (freeSource != 0) {
        TransferQueue_PushAndFree(0, destination, source, byteCount);
    } else {
        TransferQueue_Push(0, destination, source, byteCount);
    }
}
