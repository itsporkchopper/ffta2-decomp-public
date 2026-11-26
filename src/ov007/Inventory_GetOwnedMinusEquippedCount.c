#include "types.h"
extern s32 Inventory_GetOwnedCount(u32 a);
extern s32 Inventory_GetEquippedCount(u32 a);
s32 Inventory_GetOwnedMinusEquippedCount(u32 itemId)
{
    s32 ownedCount = Inventory_GetOwnedCount(itemId);
    return ownedCount - Inventory_GetEquippedCount(itemId);
}
