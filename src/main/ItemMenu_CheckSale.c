#include "types.h"

extern s32 ItemMenu_CanSellItem(u32);

u32 ItemMenu_CheckSale(u32 itemId, u32 equippedQuantity, u32 ownedQuantity)
{
    if (ItemMenu_CanSellItem(itemId) == 0) return 1;
    if (ownedQuantity == 0) return 3;
    if (equippedQuantity == ownedQuantity) return 2;
    return 0;
}
