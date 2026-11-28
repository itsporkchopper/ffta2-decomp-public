#include "types.h"

typedef struct {
    u16 *inventoryEntry;
    u32 itemNameTextAddress;
    u32 equipmentCheckFlags;
    u32 candidateAllowed : 1;
} PartyMenuBankedItemBuildRow;

typedef struct {
    PartyMenuBankedItemBuildRow rows[0x90];
    u8 rowOrder[0x90];
    s16 rowCount;
    s16 h992;
    s16 firstVisibleIndex;
    s16 selectedIndex;
} PartyMenuBankedItemBuildBank;

typedef struct {
    s8 activeBankIndex;
    s8 bankCount;
    u8 equipmentSlotIndex;
    u8 bankContentMode;
    u16 rememberedSelectedItemId;
    u16 h6;
    PartyMenuBankedItemBuildBank banks[8];
    u8 pad[0x440];
    s32 f17pad : 17;
    s32 restoreRememberedItemSelection : 1;
} PartyMenuBankedItemBuildStateAccessView;

typedef struct {
    u8 pad0[0x9e];
    s16 columnCount;
    u8 pada0[2];
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} PartyMenuBankedItemBuildListSelectionPrefixView;

typedef struct {
    u8 pad0[0x7c];
    PartyMenuBankedItemBuildListSelectionPrefixView *listWidget;
    u8 pad80[0x204 - 0x80];
    s32 equipmentSlotIndex;
    s32 initialItemIdOverride;
    u8 pad20c[0x214 - 0x20c];
    s32 initialSelectedRowIndex;
    PartyMenuBankedItemBuildStateAccessView *bankedItemState;
} PartyMenuBankedItemBuildWindowPrefixView;

extern void *PartyMenu_GetSelectedEntry(PartyMenuBankedItemBuildWindowPrefixView *);
extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Inventory_CountOwnedCategorySevenEntries(void);
extern u16 *Inventory_GetOwnedEntryByOrdinal(s32);
extern s32 ItemMenu_GetItemCategory(u32);
extern u32 Unit_CheckEquipmentCandidate(void *, void *, u32, u32 *);
typedef struct {
    u32 pad : 2;
    u32 hideDisallowedEquipmentCandidates : 1;
} PartyMenuBankedCandidateFilterOptionBits;

extern PartyMenuBankedCandidateFilterOptionBits *SaveData_GetMenuOptionFlags(void);
extern u32 Msg_GetString(u16, s32, s32);
extern u16 *Unit_GetProperty(void *, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void PartyMenu_BuildBankedItemRows(PartyMenuBankedItemBuildWindowPrefixView *window) {
    void *selectedUnit = PartyMenu_GetSelectedEntry(window);
    PartyMenuBankedItemBuildStateAccessView *bankedItemState = window->bankedItemState;
    PartyMenuBankedItemBuildBank *bank;
    u16 *inventoryEntry;
    PartyMenuBankedItemBuildRow *itemRow;
    s32 j;
    s32 i;
    u32 equipmentCheckFlags;
    u16 ownedEntryCount;
    u32 candidateAllowed;
    u16 preferredItemId;
    s32 unselectedBankIndex;
    ownedEntryCount = Inventory_CountOwnedEquipmentEntries() + Inventory_CountOwnedCategorySevenEntries();
    equipmentCheckFlags = 0;
    i = 0;
    bankedItemState->equipmentSlotIndex = window->equipmentSlotIndex;
    candidateAllowed = 1;
    bank = &bankedItemState->banks[0];
    goto c1;
b1:
    bank->rowCount = 0;
    bank->firstVisibleIndex = 0;
    bank->selectedIndex = 0;
    i++;
    bank++;
c1:
    if (i < bankedItemState->bankCount) goto b1;
    j = 0;
    goto c2;
b2:
    inventoryEntry = Inventory_GetOwnedEntryByOrdinal(j);
    bank = &bankedItemState->banks[0];
    i = 0;
    goto c3;
b3:
    itemRow = &bank->rows[bank->rowCount];
    if (bankedItemState->bankContentMode == 0 && i == 7) {
        goto next3;
    }
    if (i != ItemMenu_GetItemCategory(*inventoryEntry)) {
        goto next3;
    }
    if (bank->rowCount >= 0x90) {
        goto next2;
    }
    if (bankedItemState->bankContentMode == 0) {
        equipmentCheckFlags = Unit_CheckEquipmentCandidate(selectedUnit, inventoryEntry, bankedItemState->equipmentSlotIndex, &candidateAllowed);
        if (SaveData_GetMenuOptionFlags()->hideDisallowedEquipmentCandidates == 1 && candidateAllowed == 0) {
            goto next3;
        }
    }
    itemRow->inventoryEntry = inventoryEntry;
    itemRow->equipmentCheckFlags = equipmentCheckFlags;
    itemRow->candidateAllowed = candidateAllowed;
    itemRow->itemNameTextAddress = Msg_GetString(*itemRow->inventoryEntry + 0x2af8, 0, 0);
    bank->rowOrder[bank->rowCount] = bank->rowCount;
    bank->rowCount = bank->rowCount + 1;
    goto next2;
next3:
    i++;
    bank++;
c3:
    if (i < bankedItemState->bankCount) goto b3;
next2:
    j++;
c2:
    if (j < ownedEntryCount) goto b2;
    preferredItemId = 0;
    if (bankedItemState->bankContentMode == 0) {
        u16 *equippedItemIds = Unit_GetProperty(selectedUnit, 0x25);
        if (equippedItemIds != 0) {
            preferredItemId = equippedItemIds[bankedItemState->equipmentSlotIndex];
        }
        if (window->initialItemIdOverride > 0) {
            preferredItemId = window->initialItemIdOverride;
        }
    } else {
        if (window->initialItemIdOverride > 0) {
            preferredItemId = window->initialItemIdOverride;
        }
        if (bankedItemState->restoreRememberedItemSelection) {
            preferredItemId = bankedItemState->rememberedSelectedItemId;
        }
    }
    if (preferredItemId != 0) {
        bank = &bankedItemState->banks[0];
        j = 0;
        goto c4;
b4:
        if (bankedItemState->activeBankIndex != -1) {
            goto done4;
        }
        i = 0;
        goto c5;
b5:
        itemRow = &bank->rows[bank->rowOrder[i]];
        if (itemRow->inventoryEntry != 0 && *itemRow->inventoryEntry == preferredItemId) {
            s32 flattenedListIndex;
            PartyMenuBankedItemBuildListSelectionPrefixView *listWidget;
            bankedItemState->activeBankIndex = j;
            window->initialSelectedRowIndex = i;
            UiList_SetScrollAndSelection(window->listWidget, 0, i, 0);
            listWidget = window->listWidget;
            if (listWidget != 0) {
                flattenedListIndex = listWidget->columnCount * listWidget->scrollRow + (listWidget->scrollColumn + listWidget->cursorColumn);
            } else {
                flattenedListIndex = 0;
            }
            bank->firstVisibleIndex = flattenedListIndex;
            listWidget = window->listWidget;
            if (listWidget != 0) {
                flattenedListIndex = listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow) + (listWidget->scrollColumn + listWidget->cursorColumn);
            } else {
                flattenedListIndex = 0;
            }
            bank->selectedIndex = flattenedListIndex;
            goto next4;
        }
        i++;
c5:
        if (i < ((volatile PartyMenuBankedItemBuildBank *)bank)->rowCount) goto b5;
next4:
        j++;
        bank++;
c4:
        if (j < bankedItemState->bankCount) goto b4;
    }
done4:
    unselectedBankIndex = -1;
    j = 0;
    goto c6;
b6:
    if (bankedItemState->banks[j].rowCount > 0) {
        if (bankedItemState->activeBankIndex == unselectedBankIndex) {
            bankedItemState->activeBankIndex = j;
            goto end6;
        }
    }
    j++;
c6:
    if (j < ((volatile PartyMenuBankedItemBuildStateAccessView *)bankedItemState)->bankCount) goto b6;
end6:
    if (bankedItemState->activeBankIndex == unselectedBankIndex) {
        bankedItemState->activeBankIndex = 0;
    }
}
