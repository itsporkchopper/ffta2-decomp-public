#include "types.h"

extern u32 gShopSubBgIconSlotAddresses[];
extern u8 gShopSubBgIconFallbackBuffer[];
extern void SubBgChar_QueueTransfer(u32 a, u8 *b, u32 c, u32 d, u32 e);

void Shop_QueueSubBgIconFallback(u32 i)
{
    SubBgChar_QueueTransfer(1, gShopSubBgIconFallbackBuffer, gShopSubBgIconSlotAddresses[i], 0x80, 0);
}
