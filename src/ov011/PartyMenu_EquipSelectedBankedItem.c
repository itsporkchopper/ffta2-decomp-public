#include "types.h"

typedef struct {
    u16 *inventoryEntry;
    u32 w4;
    u32 equipmentCheckFlags;
    u32 candidateAllowed : 1;
} PartyMenuBankedRowAccess;

typedef struct {
    PartyMenuBankedRowAccess rows[0x90];
    u8 rowOrder[0x90];
    s16 cnt;
    s16 reorderSourceEntryIndex;
    s16 firstVisibleIndex;
    s16 selectedIndex;
} PartyMenuBankedItemBank;

typedef struct {
    s8 activeBankIndex;
    s8 n;
    u8 equipmentSlotIndex;
    u8 b3;
    u16 h4;
    s16 h6;
    PartyMenuBankedItemBank banks[8];
} PartyMenuBankedItemStateAccess;

typedef struct {
    u8 pad0[0x44];
    u16 equippedItemIds[5];
} PartyMenuUnitEquipmentPrefixView;

typedef struct {
    u8 pad0[0x218];
    PartyMenuBankedItemStateAccess *bankedItemState;
    s32 pad21c_lo : 17;
    s32 f17 : 1;
} PartyMenuBankedListWindowAccess;

typedef struct {
    u32 w0;
    u32 w4;
    s32 rowIndex;
} PartyMenuBankedSelectionEvent;

extern PartyMenuUnitEquipmentPrefixView *PartyMenu_GetSelectedEntry(PartyMenuBankedListWindowAccess *);
extern void Unit_ClearEquipmentForReplacement(void *, u32, u32, s32);
extern u32 Unit_CheckEquipmentCandidate(void *, void *, u32, u32 *);
extern void Unit_SetEquipmentSlot(void *, u32, u32, s32);
extern void ItemInfo_RequestRefresh(void);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuBankedListWindowAccess *);

#pragma opt_lifetimes off
void PartyMenu_EquipSelectedBankedItem(PartyMenuBankedListWindowAccess *self, PartyMenuBankedSelectionEvent *selectionEvent) {
    PartyMenuBankedItemBank *activeBank;
    PartyMenuBankedItemStateAccess *bankedItemState;
    u8 rowEntryIndex;
    PartyMenuBankedRowAccess *selectedRow;
    PartyMenuUnitEquipmentPrefixView *unit;
    u32 equipmentCheckFlags;
    u32 candidateAllowed;
    s32 i;
    bankedItemState = self->bankedItemState;
    activeBank = &bankedItemState->banks[bankedItemState->activeBankIndex];
    rowEntryIndex = activeBank->rowOrder[selectionEvent->rowIndex];
    selectedRow = &activeBank->rows[rowEntryIndex];
    unit = PartyMenu_GetSelectedEntry(self);
    Unit_ClearEquipmentForReplacement(unit, bankedItemState->equipmentSlotIndex, *activeBank->rows[rowEntryIndex].inventoryEntry, 1);
    equipmentCheckFlags = Unit_CheckEquipmentCandidate(unit, activeBank->rows[rowEntryIndex].inventoryEntry, bankedItemState->equipmentSlotIndex, &candidateAllowed);
    if ((equipmentCheckFlags & 0x20) && candidateAllowed != 0) {
        i = 0;
        goto cond;
body:
        if (*selectedRow->inventoryEntry == unit->equippedItemIds[i]) {
            Unit_ClearEquipmentForReplacement(unit, (u8)i, *selectedRow->inventoryEntry, 1);
            goto done;
        }
        i++;
cond:
        if (i < 5) goto body;
    }
done:
    Unit_SetEquipmentSlot(unit, bankedItemState->equipmentSlotIndex, *selectedRow->inventoryEntry, 1);
    selectedRow->equipmentCheckFlags = equipmentCheckFlags;
    selectedRow->candidateAllowed = candidateAllowed;
    ItemInfo_RequestRefresh();
    Sound_PlayMenuHenseiEffect(0);
    self->f17 = 0;
    PartyMenu_BeginLinkedWindowHide(self);
}
