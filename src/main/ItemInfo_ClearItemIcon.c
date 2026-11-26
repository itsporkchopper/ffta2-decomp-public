#include "types.h"

extern u32 data_021326e8[];
extern u8 gItemInfoIconClearTransferBuffer[];
extern void SubBgChar_QueueTransfer(u32 a, void *b, u32 c, u32 d, u32 e);

void ItemInfo_ClearItemIcon(u32 iconSlot, u32 bgIndex)
{
    SubBgChar_QueueTransfer(bgIndex, gItemInfoIconClearTransferBuffer, data_021326e8[iconSlot], 0x80, 0);
}
