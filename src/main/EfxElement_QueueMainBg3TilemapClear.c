#include "types.h"
#include "efx_element.h"

extern void TransferQueue_Push(s32 a, s32 b, s32 c, u32 d);

void EfxElement_QueueMainBg3TilemapClear(EfxBg3Element *element)
{
    u8 *tilemapInfo = ((EfxBg3ElementResource *)element->base.elementResource)->bg3Resource;
    u32 byteCount;
    if (tilemapInfo == 0 || (byteCount = *(u32 *)(tilemapInfo + 0x1c)) == 0) return;
    TransferQueue_Push(0xd, 0, 0, byteCount);
}
