#include "types.h"

extern s32 ItemMenu_CanSellItem(u32);

u32 ItemMenu_CheckSale(u32 a, u32 b, u32 c)
{
    if (ItemMenu_CanSellItem(a) == 0) return 1;
    if (c == 0) return 3;
    if (b == c) return 2;
    return 0;
}
