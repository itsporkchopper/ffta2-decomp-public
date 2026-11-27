#include "types.h"
extern u8 data_02130bd4[];
extern u8 data_02130bd8[];
extern void TransferQueue_Push(s32, s32, void *, s32);
void MenuGraphics_QueueSubBg1TilePairUpdateFromBuffers(void)
{
    TransferQueue_Push(0x19, 0x59e, data_02130bd4, 2);
    TransferQueue_Push(0x19, 0x5a0, data_02130bd8, 2);
}
