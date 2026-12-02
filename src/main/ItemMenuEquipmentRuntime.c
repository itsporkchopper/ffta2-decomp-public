#include "item_data.h"

typedef struct {
    u8 pad0[8];
    u8 *equipmentListBuffer;
    u32 selectedUnit;
    u8 equipmentSlot;
    u8 savedFirstVisibleIndex;
    u8 savedSelectedIndex;
    u8 pad13;
    u32 equipmentListInputEnabled;
    u8 pad18[8];
    u32 equipmentListState;
    u32 equipmentStateResetFlag;
} ItemMenuEquipmentControlState;

typedef struct {
    u32 selectedCategoryOffset;
    u32 selectedItemId : 16;
    u32 inventoryAtCapacity : 1;
} ItemMenuEquipmentListResult;

typedef struct {
    u16 itemId;
    u8 flagsOffset2;
    u8 flagsOffset3;
} ItemMenuEquipmentCandidate;

extern ItemMenuEquipmentControlState gItemMenuControlStateStorage;
extern u8 gItemMenuEquipmentItemState[0x19c];
extern struct { u32 overlaySlotId; u32 categoryIndex; } gShopOverlaySlotId;

extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern s32 Inventory_GetOwnedCount(u32 itemId);
extern void ItemMenu_RunEquipmentList(void);
extern void *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 taskId);
extern s32 ItemMenu_BuildItemList(u16 *buf, u32 i);
extern u32 Unit_CheckEquipmentCandidate(u32 unit, u32 candidateAddress, u32 equipmentSlot, u32 *canEquipOut);
extern void ItemMenu_SetItemListingFlag(u32 n, s32 enabled);
extern s32 ItemMenu_GetEquipmentRowIndicatorFlag(u32 itemId);
extern void ItemMenu_SetEquipmentRowIndicatorFlag(u32 itemId, s32 enabled);

void ItemMenu_ResetEquipmentItemState(void)
{
    gItemMenuControlStateStorage.equipmentStateResetFlag = 1;
    MI_CpuFill8(gItemMenuEquipmentItemState, 0, sizeof(gItemMenuEquipmentItemState));
}

void ItemMenu_ClearEquipmentStateResetFlag(void)
{
    gItemMenuControlStateStorage.equipmentStateResetFlag = 0;
}

u32 ItemMenu_ReadEquipmentListResult(ItemMenuEquipmentListResult *resultOut)
{
    u8 *equipmentListBuffer;
    if (resultOut != 0 && (equipmentListBuffer = gItemMenuControlStateStorage.equipmentListBuffer) != 0) {
        resultOut->selectedItemId = *(u16 *)(equipmentListBuffer + equipmentListBuffer[0xa09] * 2 + 8);
        resultOut->selectedCategoryOffset = *(u32 *)(gItemMenuControlStateStorage.equipmentListBuffer + 0xa10);
        if (gItemMenuControlStateStorage.equipmentListState == 8 || gItemMenuControlStateStorage.equipmentListState == 0xa) {
            if (Inventory_GetOwnedCount((u16)resultOut->selectedItemId) == 99) resultOut->inventoryAtCapacity = 1;
            else resultOut->inventoryAtCapacity = 0;
        }
    }
    return gItemMenuControlStateStorage.equipmentListState;
}

#pragma opt_propagation off

void ItemMenu_RequestEquipmentList(u32 unit, u8 equipmentSlot)
{
    u32 one = 1;
    u32 savedCategoryIndex = ((volatile typeof(gShopOverlaySlotId) *)&gShopOverlaySlotId)->categoryIndex;
    gItemMenuControlStateStorage.equipmentListState = one;
    if (savedCategoryIndex != 9) return;
    gItemMenuControlStateStorage.selectedUnit = unit;
    gItemMenuControlStateStorage.equipmentSlot = equipmentSlot;
    gItemMenuControlStateStorage.equipmentListInputEnabled = 0;
    Task_Create(3, (u32)ItemMenu_RunEquipmentList, 0x1000, 0xaf);
}
#pragma opt_propagation reset

void ItemMenu_SaveOrResetEquipmentListPosition(s32 savePosition)
{
    gItemMenuControlStateStorage.equipmentListState = 4;
    if (savePosition != 0) {
        gItemMenuControlStateStorage.savedSelectedIndex = gItemMenuControlStateStorage.equipmentListBuffer[0xa09];
        gShopOverlaySlotId.categoryIndex = *(u32 *)(gItemMenuControlStateStorage.equipmentListBuffer + 0xa10);
        gItemMenuControlStateStorage.savedFirstVisibleIndex = (gItemMenuControlStateStorage.equipmentListBuffer + *(u32 *)(gItemMenuControlStateStorage.equipmentListBuffer + 0xa10))[0xa1c];
        return;
    }
    gItemMenuControlStateStorage.savedSelectedIndex = 0;
    gShopOverlaySlotId.categoryIndex = 9;
    gItemMenuControlStateStorage.savedFirstVisibleIndex = 0;
}

void ItemMenu_SetEquipmentListInputEnabled(u32 equipmentListInputEnabled)
{
    gItemMenuControlStateStorage.equipmentListInputEnabled = equipmentListInputEnabled;
}

u32 ItemMenu_GetEquipmentListInputEnabled(void)
{
    return gItemMenuControlStateStorage.equipmentListInputEnabled;
}

u32 ItemMenu_CountEquipmentCandidates(u32 unit, u8 equipmentSlot)
{
    s32 categoryIndex;
    s32 candidateIndex;
    u32 eligibleCount;
    s32 candidateCount;
    u32 canEquip;
    ItemMenuEquipmentCandidate candidate;
    u16 candidateItemIds[0x100];
    eligibleCount = 0;
    gItemMenuControlStateStorage.selectedUnit = unit;
    categoryIndex = 0;
    gItemMenuControlStateStorage.equipmentSlot = equipmentSlot;
    goto cond1;
body1:
    candidateCount = ItemMenu_BuildItemList(candidateItemIds, categoryIndex & 0xff);
    candidateIndex = 0;
    goto cond2;
body2:
    candidate.itemId = candidateItemIds[candidateIndex];
    candidate.flagsOffset2 = 0;
    candidate.flagsOffset3 = 1;
    Unit_CheckEquipmentCandidate(unit, (u32)&candidate, equipmentSlot, &canEquip);
    candidateIndex++;
    if (canEquip != 0) eligibleCount = (u16)(eligibleCount + 1);
cond2:
    if (candidateIndex < candidateCount) goto body2;
    categoryIndex++;
cond1:
    if (categoryIndex < 7) goto body1;
    return eligibleCount;
}

void ItemMenu_RetainEquipmentItemState(u32 itemId)
{
    u32 retainCount = gItemMenuEquipmentItemState[itemId] & 0x3f;
    ItemDataRecord *itemData = ItemData_GetRecord(itemId);
    u8 updatedRetainCount = retainCount + 1;
    gItemMenuEquipmentItemState[itemId] = (gItemMenuEquipmentItemState[itemId] & 0xc0) | (updatedRetainCount & 0x3f);
    if (itemData->flags.bits.flag05 == 1) {
        ItemMenu_SetItemListingFlag(itemId, 0);
        gItemMenuEquipmentItemState[itemId] |= 0x40;
    }
    if (ItemMenu_GetEquipmentRowIndicatorFlag(itemId) == 0) return;
    ItemMenu_SetEquipmentRowIndicatorFlag(itemId, 0);
    gItemMenuEquipmentItemState[itemId] |= 0x80;
}

void ItemMenu_ReleaseEquipmentItemState(u32 itemId)
{
    u32 updatedRetainCount = ((gItemMenuEquipmentItemState[itemId] & 0x3f) - 1) & 0xff;
    gItemMenuEquipmentItemState[itemId] = (gItemMenuEquipmentItemState[itemId] & 0xc0) | (updatedRetainCount & 0x3f);
    if (updatedRetainCount != 0) return;
    if (gItemMenuEquipmentItemState[itemId] & 0x40) {
        ItemMenu_SetItemListingFlag(itemId, 1);
        gItemMenuEquipmentItemState[itemId] &= ~0x40;
    }
    if (gItemMenuEquipmentItemState[itemId] & 0x80) {
        ItemMenu_SetEquipmentRowIndicatorFlag(itemId, 1);
        gItemMenuEquipmentItemState[itemId] &= ~0x80;
    }
}
