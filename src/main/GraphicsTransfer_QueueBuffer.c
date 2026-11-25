#include "types.h"
extern void TransferQueue_PushAndFree(u32, u32, u32, u32);
extern void TransferQueue_Push(u32, u32, u32, u32);
void GraphicsTransfer_QueueBuffer(u32 a, u32 b, u32 c, u32 d) {
    if (d != 0) {
        TransferQueue_PushAndFree(0, b, a, c);
    } else {
        TransferQueue_Push(0, b, a, c);
    }
}
