#include "types.h"

extern u8 *func_020bd270(void);

u32 ItemMenu_CheckPurchase(u32 a, u32 b, u32 c)
{
    if (b > *(u32 *)(func_020bd270() + 0x25dc)) return 1;
    if (c >= 0x63) return 2;
    return 0;
}
