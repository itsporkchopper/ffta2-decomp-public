#include "types.h"
extern u8 gMenuGraphicsUnitStripTensDigitTileIndex[];
extern u8 gMenuGraphicsUnitStripOnesDigitTileIndex[];
extern void TransferQueue_Push(s32, s32, void *, s32);
void MenuGraphics_QueueSubBg1TilePairUpdateFromBuffers(void)
{
    TransferQueue_Push(0x19, 0x59e, gMenuGraphicsUnitStripTensDigitTileIndex, 2);
    TransferQueue_Push(0x19, 0x5a0, gMenuGraphicsUnitStripOnesDigitTileIndex, 2);
}
