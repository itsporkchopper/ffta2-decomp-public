#include "types.h"
extern struct { u32 pad0; u32 f4; } data_02130174;
extern void TransferQueue_Push(s32, s32, u32, s32);
void MenuGraphics_QueueSubBg1TilePairUpdate(void)
{
    if (data_02130174.f4 == 0) return;
    TransferQueue_Push(0x19, 0x59e, data_02130174.f4, 2);
    TransferQueue_Push(0x19, 0x5a0, data_02130174.f4, 2);
}
