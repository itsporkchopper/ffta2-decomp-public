#include "types.h"

typedef struct {
    u16 *inventoryEntry;
    u32 itemNameTextAddress;
    u32 equipmentCheckFlags;
    s32 equipmentSelectionAllowed : 1;
    s32 reorderMarked : 1;
} PartyMenuBankedRowAccess;

typedef struct {
    PartyMenuBankedRowAccess rows[0x90];
    u8 order[0x92];
    s16 reorderSourceEntryIndex;
    u8 pad[0x998 - 0x994];
} PartyMenuBankedSelectionBankView;

typedef struct {
    u32 savedFirstVisibleIndex : 8;
    u32 savedSelectedIndex : 8;
    u32 itemReorderActive : 1;
} PartyMenuBankedSelectionBits;

typedef struct {
    s8 activeBankIndex;
    u8 bankCount;
    u8 equipmentSlotIndex;
    u8 bankContentMode;
    u8 pad4[2];
    s16 requestedTouchBankIndex;
    PartyMenuBankedSelectionBankView banks[8];
    u8 pad[0x440];
    PartyMenuBankedSelectionBits reorderSelection;
} PartyMenuBankedSelectionStateView;

typedef struct {
    u8 pad[0x7c];
    u8 *contentWindow;
    u8 pad2[0xb9 - 0x80];
    s8 b9;
    s8 ba;
} PartyMenuBankedSelectionChildPrefixView;

typedef struct {
    u8 pad[0x7c];
    PartyMenuBankedSelectionChildPrefixView *listChild;
    u8 pad2[0x212 - 0x80];
    u16 messageId;
    u8 pad3[0x218 - 0x214];
    PartyMenuBankedSelectionStateView *listState;
    s32 pad21c : 17;
    s32 f21c : 1;
} PartyMenuBankedSelectionWindowPrefixView;

typedef struct { u8 pad[8]; s32 rowIndex; } PartyMenuBankedSelectionMessagePrefixView;

extern void *PartyMenu_GetSelectedEntry(void *);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void Sound_PlayMenuEffect(s32);
extern void Inventory_MoveEntryToEntryPosition(void *, void *);
extern void PartyMenu_BuildBankedItemRows(void *);
extern void PartyMenu_UpdateVisibleBankItemIcons(void *);
extern void UiElements_ClearTextUploadMarks(void *);
extern s32 Unit_GetEquipmentSlotAbilityLossMask(void *, u32);
typedef struct { u32 f0 : 1; u32 f1 : 1; u32 hideDisallowedEquipmentCandidates : 1; } PartyMenuBankedCandidateFilterOptionBits;
extern PartyMenuBankedCandidateFilterOptionBits *SaveData_GetMenuOptionFlags(void);
extern void PartyMenu_BeginLinkedWindowHide(void *);
extern void PartyMenu_EquipSelectedBankedItem(void *, void *);
extern u32 PartyMenu_SelectItemValidationMessageId(u32, u32);

s32 PartyMenu_ProcessBankedItemSelection(PartyMenuBankedSelectionWindowPrefixView *window, PartyMenuBankedSelectionMessagePrefixView *message)
{
    PartyMenuBankedSelectionStateView *listState = window->listState;
    u8 *selectedUnit;
    u32 rowEntryIndex;
    PartyMenuBankedRowAccess *selectedRow;
    PartyMenuBankedSelectionBankView *activeBank;
    activeBank = &listState->banks[listState->activeBankIndex];
    rowEntryIndex = activeBank->order[message->rowIndex];
    selectedRow = &activeBank->rows[rowEntryIndex];
    selectedUnit = PartyMenu_GetSelectedEntry(window);

    if (window->listChild != 0) {
        window->listChild->b9 = -1;
    }
    if (window->listChild != 0) {
        window->listChild->ba = -1;
    }
    if (listState->bankContentMode == 2) {
        return 1;
    }
    if (listState->bankContentMode == 1) {
        if (selectedRow->reorderMarked) {
            Sound_PlayMenuHenseiEffect(3);
            selectedRow->reorderMarked = 0;
            if (activeBank->reorderSourceEntryIndex != message->rowIndex) {
                Inventory_MoveEntryToEntryPosition(activeBank->rows[message->rowIndex].inventoryEntry, activeBank->rows[activeBank->reorderSourceEntryIndex].inventoryEntry);
                PartyMenu_BuildBankedItemRows(window);
                PartyMenu_UpdateVisibleBankItemIcons(window);
                if (window->listChild != 0 && window->listChild->contentWindow != 0) {
                    UiElements_ClearTextUploadMarks(window->listChild->contentWindow + 0x24);
                }
            }
            listState->reorderSelection.itemReorderActive = 0;
        } else {
            u8 *listChildBytes;
            s32 flattenedListIndex;
            listState->requestedTouchBankIndex = -1;
            listState->reorderSelection.itemReorderActive = 1;
            listChildBytes = (u8 *)window->listChild;
            if (listChildBytes == 0) {
                flattenedListIndex = 0;
            } else {
                flattenedListIndex = *(s16 *)(listChildBytes + 0x9e) * *(s16 *)(listChildBytes + 0xa6)
                    + (*(s16 *)(listChildBytes + 0xa8) + *(s16 *)(listChildBytes + 0xa2));
            }
            listState->reorderSelection.savedFirstVisibleIndex = flattenedListIndex;
            listChildBytes = (u8 *)window->listChild;
            if (listChildBytes == 0) {
                flattenedListIndex = 0;
            } else {
                flattenedListIndex = *(s16 *)(listChildBytes + 0x9e) * (*(s16 *)(listChildBytes + 0xa6) + *(s16 *)(listChildBytes + 0xa4))
                    + (*(s16 *)(listChildBytes + 0xa8) + *(s16 *)(listChildBytes + 0xa2));
            }
            listState->reorderSelection.savedSelectedIndex = flattenedListIndex;
            Sound_PlayMenuEffect(1);
            selectedRow->reorderMarked = 1;
            activeBank->reorderSourceEntryIndex = rowEntryIndex;
        }
        return 1;
    }
    if (selectedRow->equipmentSelectionAllowed) {
        if (*selectedRow->inventoryEntry == ((u16 *)(selectedUnit + 0x44))[listState->equipmentSlotIndex]) {
            window->f21c = 0;
            Sound_PlayMenuHenseiEffect(0);
            PartyMenu_BeginLinkedWindowHide(window);
            return 0;
        }
        if (Unit_GetEquipmentSlotAbilityLossMask(selectedUnit, listState->equipmentSlotIndex) != 0) {
            if (window->listChild != 0) {
                window->listChild->ba = 0xb;
            }
            window->messageId = 0xcb2a;
            return 2;
        }
        PartyMenu_EquipSelectedBankedItem(window, message);
        return 0;
    }
    window->messageId = 0xffff;
    if (SaveData_GetMenuOptionFlags()->hideDisallowedEquipmentCandidates == 0) {
        window->messageId = PartyMenu_SelectItemValidationMessageId(selectedRow->equipmentCheckFlags, *selectedRow->inventoryEntry);
        if (window->listChild != 0) {
            window->listChild->ba = 0xb;
        }
        return 2;
    }
    if (window->listChild != 0) {
        window->listChild->ba = 0xa;
    }
    return 1;
}
