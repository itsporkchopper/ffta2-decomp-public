#include "types.h"

extern u8 *func_020bd270(void);

u32 ItemMenu_CheckPurchase(u32 a, u32 unitPrice, u32 ownedQuantity)
{
    if (unitPrice > *(u32 *)(func_020bd270() + 0x25dc)) return 1;
    if (ownedQuantity >= 0x63) return 2;
    return 0;
}
