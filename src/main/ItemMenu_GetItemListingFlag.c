#include "types.h"
extern u8 *SaveData_GetUnitRosterBase(void);
extern void BitArray_Test(void *p, u32 n);
void ItemMenu_GetItemListingFlag(u32 n)
{
    u8 *b = SaveData_GetUnitRosterBase();
    if (n > 0x19b) n = 0x19b;
    BitArray_Test(b + 0x1a8 + 0x2400, n);
}
