#include "item_data.h"

typedef struct {
    u16 id;
    s8 equippedCount;
    s8 ownedCount;
} InventoryEntry;

extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_HasItemClassPermissionOverride(void *);
extern s32 Unit_GetDataProperty(void *, s32);
extern InventoryEntry *Inventory_GetOwnedEquipmentEntryByOrdinal(s32);
extern s32 ItemMenu_GetItemCategory(u16);
extern s32 Unit_CountEquippedItemCopies(void *, u16);
extern s32 Unit_CheckEquipmentForTemplateAndType(s32, s32, s32, s32, u16 *, s32, s8);
extern s32 SaveData_GetByteVariable(s32);

u16 PartyMenu_SelectRankedEquipmentCandidate(void *unit, u16 *equipmentItems, s32 minItemCategory, s32 maxItemCategory, s32 slotIndex) {
    InventoryEntry *inventoryEntry;
    s32 bestPrimaryStat, bestSecondaryStat;
    s32 primaryStat, secondaryStat;
    s32 i;
    s32 hasItemClassPermissionOverride;
    s32 itemCategory;
    s32 bestTertiaryStat;
    s32 tertiaryStat;
    s32 property7c;
    s32 ownedEquipmentCount;
    s32 winsTieBreak;
    u16 bestItemId;
    s32 equippedPAbilityId;
    s32 templateId;
    s32 unitType;
    s32 usedCopyCount, j;
    ItemDataRecord *itemData;

    ownedEquipmentCount = Inventory_CountOwnedEquipmentEntries();
    bestItemId = 0;
    templateId = (u8)Unit_GetProperty(unit, 4);
    unitType = (u8)Unit_GetProperty(unit, 6);
    hasItemClassPermissionOverride = Unit_HasItemClassPermissionOverride(unit);
    equippedPAbilityId = (u16)Unit_GetProperty(unit, 0x29);
    property7c = Unit_GetDataProperty(unit, 0x7c);
    bestSecondaryStat = bestPrimaryStat = -1;
    bestTertiaryStat = -1;
    i = 0;
    goto cond;
body:
    {
        winsTieBreak = 0;
        inventoryEntry = Inventory_GetOwnedEquipmentEntryByOrdinal(i);
        itemCategory = ItemMenu_GetItemCategory(inventoryEntry->id);
        if (itemCategory < minItemCategory || maxItemCategory < itemCategory) goto next;
        usedCopyCount = inventoryEntry->equippedCount - Unit_CountEquippedItemCopies(unit, inventoryEntry->id);
        j = 0;
        goto icond;
ibody:
        if (inventoryEntry->id == equipmentItems[j]) usedCopyCount++;
        j++;
icond:
        if (j <= slotIndex - 1) goto ibody;
        if (usedCopyCount >= inventoryEntry->ownedCount) goto next;
        equipmentItems[slotIndex] = inventoryEntry->id;
        if (Unit_CheckEquipmentForTemplateAndType(templateId, unitType, hasItemClassPermissionOverride, equippedPAbilityId, equipmentItems, 0, slotIndex) != 0) goto next;
        itemData = ItemData_GetRecord(inventoryEntry->id);
        primaryStat = bestPrimaryStat;
        secondaryStat = bestSecondaryStat;
        tertiaryStat = bestTertiaryStat;
        switch (itemCategory) {
        case 0:
        case 1:
        case 2:
            primaryStat = itemData->unk_13;
            secondaryStat = itemData->unk_15;
            if (inventoryEntry->id == 0x3f) primaryStat += SaveData_GetByteVariable(5);
            if (property7c > primaryStat) goto next;
            if (primaryStat == bestPrimaryStat) {
                if (secondaryStat <= bestSecondaryStat) goto next;
                winsTieBreak = 1;
            }
            break;
        case 5:
            primaryStat = itemData->unk_18;
            secondaryStat = itemData->unk_14;
            tertiaryStat = itemData->unk_16;
            if (primaryStat == bestPrimaryStat) {
                if (secondaryStat < bestSecondaryStat) goto next;
                winsTieBreak = 1;
                if (secondaryStat == bestSecondaryStat) {
                    if (tertiaryStat > bestTertiaryStat) goto fin;
                    goto next;
                }
            }
            break;
        case 3:
        case 4:
            primaryStat = itemData->unk_14;
            secondaryStat = itemData->unk_16;
            if (inventoryEntry->id == 0x152) primaryStat += SaveData_GetByteVariable(6);
            if (primaryStat == bestPrimaryStat) {
                if (secondaryStat <= bestSecondaryStat) goto next;
                winsTieBreak = 1;
            }
            break;
        default:
            break;
        }
fin:
        if (primaryStat > bestPrimaryStat || winsTieBreak) {
            bestTertiaryStat = tertiaryStat;
            bestItemId = inventoryEntry->id;
            bestPrimaryStat = primaryStat;
            bestSecondaryStat = secondaryStat;
            equipmentItems[slotIndex] = bestItemId;
        }
    }
next:
    i++;
cond:
    if (i < ownedEquipmentCount) goto body;
    return bestItemId;
}
