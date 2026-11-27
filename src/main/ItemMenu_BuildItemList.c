#include "types.h"
#pragma opt_lifetimes off
typedef struct { u32 f0; u32 mode; } G8;
extern struct { u32 f0; u32 f4_unused; G8 *listState; u32 selectedUnit; u8 equipmentSlot; } gItemMenuControlStateStorage;
typedef struct { u16 itemId; u8 b2; s8 quantity; } R;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 ItemMenu_IsItemListed(u16 a, s32 b);
extern u32 *SaveData_GetMenuOptionFlags(void);
extern void Unit_CheckEquipmentCandidate(u32 a, void *b, u32 c, void *d);
extern u32 Inventory_CountOwnedEntries(void);
extern R *Inventory_GetOwnedEntryByOrdinal(u32 i);
extern s32 ItemMenu_GetItemCategory(u16 id);
extern void Array_SortRecordsWithWorkspace(void *a, void *b, s32 c, s32 d, void *e);
extern s32 ItemMenu_CompareItemsBySortKey(u16 *a, u16 *b);

s32 ItemMenu_BuildItemList(u16 *itemIds, u32 categoryIndex)
{
    u32 mode;
    u32 i;
    u8 itemCount = 0;
    u8 sortWorkspace[0x64];
    u32 compatibilityResult;
    struct { u16 h; u8 b6; u8 b7; } itemCandidate;

    MI_CpuFill8(itemIds, 0, 0x200);
    if (gItemMenuControlStateStorage.listState == 0 || (mode = gItemMenuControlStateStorage.listState->mode) == 2) {
        u32 *r = SaveData_GetMenuOptionFlags();
        i = 0;
        if (((r[0] << 29) >> 31) == 0) {
            goto c1;
            b1:
            if (ItemMenu_IsItemListed(i, categoryIndex) != 0) {
                { itemIds[itemCount] = i; itemCount = (u8)(itemCount + 1); }
            }
            i++;
            c1:
            if ((s32)i < 0x1af) goto b1;
        } else {
            goto c2;
            b2:
            if (ItemMenu_IsItemListed(i, categoryIndex) != 0) {
                itemCandidate.h = i;
                itemCandidate.b6 = 0;
                itemCandidate.b7 = 1;
                Unit_CheckEquipmentCandidate(gItemMenuControlStateStorage.selectedUnit, &itemCandidate, gItemMenuControlStateStorage.equipmentSlot, &compatibilityResult);
                if (compatibilityResult != 0) {
                    { itemIds[itemCount] = i; itemCount = (u8)(itemCount + 1); }
                }
            }
            i++;
            c2:
            if ((s32)i < 0x1af) goto b2;
        }
    } else if (mode == 0) {
        i = itemCount;
        goto c3;
        b3:
        if (ItemMenu_IsItemListed(i, categoryIndex) != 0) {
            { itemIds[itemCount] = i; itemCount = (u8)(itemCount + 1); }
        }
        i++;
        c3:
        if ((s32)i < 0x1af) goto b3;
    } else if (mode == 1) {
        u32 inventoryCount = Inventory_CountOwnedEntries();
        i = itemCount;
        goto c4;
        b4:
        {
            R *inventoryEntry = Inventory_GetOwnedEntryByOrdinal(i);
            if (inventoryEntry->quantity > 0 && categoryIndex == ItemMenu_GetItemCategory(inventoryEntry->itemId)) {
                { itemIds[itemCount] = inventoryEntry->itemId; itemCount = (u8)(itemCount + 1); }
            }
            i++;
        }
        c4:
        if (i < inventoryCount) goto b4;
    }
    if (categoryIndex < 7 && (gItemMenuControlStateStorage.listState == 0 || gItemMenuControlStateStorage.listState->mode != 1)) {
        Array_SortRecordsWithWorkspace(sortWorkspace, itemIds, 2, itemCount, ItemMenu_CompareItemsBySortKey);
    }
    return itemCount;
}
