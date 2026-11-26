#include "types.h"

extern void TransferQueue_Push(s32 a, s32 b, s32 c, u32 d);

void EfxElement_QueueMainBg3TilemapClear(u8 *element)
{
    u8 *tilemapInfo = *(u8 **)(*(u8 **)(element + 0x10) + 0x154);
    u32 byteCount;
    if (tilemapInfo == 0 || (byteCount = *(u32 *)(tilemapInfo + 0x1c)) == 0) return;
    TransferQueue_Push(0xd, 0, 0, byteCount);
}
