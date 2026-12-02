#include "types.h"
extern s32 Inventory_GetOwnedCount(u32 itemId);
s32 EventScript_QueryItemIdIfOwned(s32 itemId)
{
    if (Inventory_GetOwnedCount(itemId) <= 0) itemId = -1;
    return itemId;
}
