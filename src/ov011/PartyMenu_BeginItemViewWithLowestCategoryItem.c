#include "types.h"

extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Inventory_CountOwnedCategorySevenEntries(void);
extern u16 *Inventory_GetOwnedEntryByOrdinal(s32);
extern s32 ItemMenu_GetItemCategory(u16);
extern void ItemInfo_BeginItemViewTransition(u32);

void PartyMenu_BeginItemViewWithLowestCategoryItem(void) {
    s32 i;
    u16 n;
    s32 min;
    u32 best;
    min = 0x400;
    n = Inventory_CountOwnedEquipmentEntries() + Inventory_CountOwnedCategorySevenEntries();
    best = 0x19c;
    i = 0;
    goto cond;
body:
    {
        u16 *p = Inventory_GetOwnedEntryByOrdinal(i);
        s32 v = ItemMenu_GetItemCategory(*p);
        if (v < min) {
            best = *p;
            min = v;
        }
    }
    i++;
cond:
    if (i < n) goto body;
    ItemInfo_BeginItemViewTransition(best);
}
