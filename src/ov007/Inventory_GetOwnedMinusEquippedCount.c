#include "types.h"
extern s32 Inventory_GetOwnedCount(u32 a);
extern s32 Inventory_GetEquippedCount(u32 a);
s32 Inventory_GetOwnedMinusEquippedCount(u32 a)
{
    s32 r = Inventory_GetOwnedCount(a);
    return r - Inventory_GetEquippedCount(a);
}
