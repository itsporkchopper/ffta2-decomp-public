#include "types.h"
extern u8 *Inventory_GetEntryArray();
u8 *Inventory_GetEntryArrayForItem(u32 a, u32 *b)
{
    u8 *p = Inventory_GetEntryArray();
    if (b == 0) return 0;
    if (a < 0x19c) { *b = 0x19c; return; }
    if (a < 0x1af) { *b = 0x13; return p + 0x670; }
    if (a >= 0x1af + 0xcc) return 0;
    *b = 0xcc;
    return p + 0x2bc + 0x400;
}
