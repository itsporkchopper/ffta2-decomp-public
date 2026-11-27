#include "types.h"
extern u8 *func_020bd270(void);
extern void BitArray_Test(void *p, u32 n);
void ItemMenu_GetItemListingFlag(u32 n)
{
    u8 *b = func_020bd270();
    if (n > 0x19b) n = 0x19b;
    BitArray_Test(b + 0x1a8 + 0x2400, n);
}
