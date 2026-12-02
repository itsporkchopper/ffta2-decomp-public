#include "save_data.h"
#pragma opt_lifetimes off
typedef struct { u32 interactionState; u32 menuMode; } ItemMenuListStateAccess;
extern struct { u32 f0; u32 f4_unused; ItemMenuListStateAccess *listState; u32 selectedUnit; u8 equipmentSlot; } gItemMenuControlStateStorage;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 ItemMenu_IsItemListed(u16 itemId, s32 categoryIndex);
extern SaveMenuOptionFlags *SaveData_GetMenuOptionFlags(void);
extern void Unit_CheckEquipmentCandidate(u32 unit, void *candidateAddress, u32 equipmentSlot, void *out);
extern u32 Inventory_CountOwnedEntries(void);
extern SaveInventoryEntry *Inventory_GetOwnedEntryByOrdinal(u32 ordinal);
extern s32 ItemMenu_GetItemCategory(u16 itemId);
extern void Array_SortRecordsWithWorkspace(void *workspace, void *base, s32 recordSize, s32 recordCount, void *compare);
extern s32 ItemMenu_CompareItemsBySortKey(u16 *x, u16 *y);

s32 ItemMenu_BuildItemList(u16 *itemIds, u32 categoryIndex)
{
    u32 menuMode;
    u32 i;
    u8 itemCount = 0;
    u8 sortWorkspace[0x64];
    u32 compatibilityResult;
    struct { u16 itemId; u8 equippedCount; u8 ownedCount; } itemCandidate;

    MI_CpuFill8(itemIds, 0, 0x200);
    if (gItemMenuControlStateStorage.listState == 0 || (menuMode = gItemMenuControlStateStorage.listState->menuMode) == 2) {
        SaveMenuOptionFlags *menuOptionFlags = SaveData_GetMenuOptionFlags();
        i = 0;
        if (menuOptionFlags->hideDisallowedEquipmentCandidates == 0) {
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
                itemCandidate.itemId = i;
                itemCandidate.equippedCount = 0;
                itemCandidate.ownedCount = 1;
                Unit_CheckEquipmentCandidate(gItemMenuControlStateStorage.selectedUnit, &itemCandidate, gItemMenuControlStateStorage.equipmentSlot, &compatibilityResult);
                if (compatibilityResult != 0) {
                    { itemIds[itemCount] = i; itemCount = (u8)(itemCount + 1); }
                }
            }
            i++;
            c2:
            if ((s32)i < 0x1af) goto b2;
        }
    } else if (menuMode == 0) {
        i = itemCount;
        goto c3;
        b3:
        if (ItemMenu_IsItemListed(i, categoryIndex) != 0) {
            { itemIds[itemCount] = i; itemCount = (u8)(itemCount + 1); }
        }
        i++;
        c3:
        if ((s32)i < 0x1af) goto b3;
    } else if (menuMode == 1) {
        u32 inventoryCount = Inventory_CountOwnedEntries();
        i = itemCount;
        goto c4;
        b4:
        {
            SaveInventoryEntry *inventoryEntry = Inventory_GetOwnedEntryByOrdinal(i);
            if (inventoryEntry->ownedCount > 0 && categoryIndex == ItemMenu_GetItemCategory(inventoryEntry->itemId)) {
                { itemIds[itemCount] = inventoryEntry->itemId; itemCount = (u8)(itemCount + 1); }
            }
            i++;
        }
        c4:
        if (i < inventoryCount) goto b4;
    }
    if (categoryIndex < 7 && (gItemMenuControlStateStorage.listState == 0 || gItemMenuControlStateStorage.listState->menuMode != 1)) {
        Array_SortRecordsWithWorkspace(sortWorkspace, itemIds, 2, itemCount, ItemMenu_CompareItemsBySortKey);
    }
    return itemCount;
}
