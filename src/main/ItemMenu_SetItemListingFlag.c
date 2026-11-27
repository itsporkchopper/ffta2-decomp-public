#include "types.h"
extern u8 *SaveData_GetUnitRosterBase(void);
extern void BitArray_Set(void *p, u32 n, u32 v);
void ItemMenu_SetItemListingFlag(u32 n, u32 v)
{
    u8 *b = SaveData_GetUnitRosterBase();
    if (n > 0x19b) n = 0x19b;
    BitArray_Set(b + 0x1a8 + 0x2400, n, v);
}
