#include "types.h"

typedef struct {
    u8 pad0[0x44];
    u16 equipmentItemIds[5];
} MenuUnitEquipmentSourcePrefixView;

typedef struct {
    MenuUnitEquipmentSourcePrefixView *unit;
    u8 pad4[0x5c - 4];
    u16 equipmentItemIdsSnapshot[5];
    u16 h66;
    u16 rAbilityIdSnapshot;
    u16 pAbilityIdSnapshot;
    u8 b6c;
    u8 b6d;
    u8 tileX;
    u8 tileY;
} MenuUnitListBuildEntryView;

typedef struct {
    u8 pad0[8];
    MenuUnitListBuildEntryView *entries;
    MenuUnitListBuildEntryView *extraEntry;
    void *animationManager;
    u8 pad14[4];
    void *paletteOverrideBuffer;
    u8 pad1c[0x24 - 0x1c];
    u8 b24[0x144 - 0x24];
    s8 selectedEntryIndex;
    s8 entryCount;
    s8 spriteCreationCursor;
    s8 spriteCreationBatchSpan;
} MenuUnitListBuildContextPrefixView;

extern MenuUnitListBuildContextPrefixView gMenuUnitListRuntimeHeader;
extern s32 UnitList_CollectUnits(s32, s32, void *, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 UnitSort_GetComparator(s32);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void *MenuSprites_GetAnimationManager(void);
extern s32 PartyMenu_GetEntryMode(void);
extern void ItemInfo_SetUnit(void *);
extern void ItemInfo_ShowEquipment(s32);
extern u32 Unit_GetProperty(void *, s32);

#pragma opt_lifetimes off
void MenuUnitList_BuildEntries(s32 requestedBatchSpan) {
    MenuUnitListBuildContextPrefixView *listContext = &gMenuUnitListRuntimeHeader;
    u32 collectedUnits[24];
    u32 sortedUnits[24];
    u8 sortWorkspace[0x64];
    s32 signedAllocationByteCount;
    s32 allocateFromFront;
    s32 entryStorageByteCount;
    MenuUnitListBuildEntryView *entry;
    s32 entryIndex;
    listContext->entryCount = UnitList_CollectUnits(6, 0, collectedUnits, 0x18);
    listContext->selectedEntryIndex = 0;
    MI_CpuFill8(sortedUnits, 0, 0x60);
    entryIndex = 0;
    goto c1;
b1:
    sortedUnits[entryIndex] = collectedUnits[entryIndex];
    entryIndex++;
c1:
    if (entryIndex < listContext->entryCount) goto b1;
    Array_SortRecordsWithWorkspace(sortWorkspace, sortedUnits, 4, listContext->entryCount, UnitSort_GetComparator(1));
    entryStorageByteCount = (listContext->entryCount + 2) * 0x70;
    signedAllocationByteCount = entryStorageByteCount; allocateFromFront = entryStorageByteCount < 0 ? 0 : (signedAllocationByteCount = entryStorageByteCount, 1);
    listContext->entries = Mem_AllocFromHeap(7, signedAllocationByteCount >= 0 ? signedAllocationByteCount : -signedAllocationByteCount, 2, allocateFromFront);
    MI_CpuFill8(listContext->entries, 0, signedAllocationByteCount);
    listContext->animationManager = MenuSprites_GetAnimationManager();
    entryIndex = 0;
    listContext->paletteOverrideBuffer = 0;
    listContext->extraEntry = 0;
    entry = listContext->entries;
    goto c2;
b2:
    entry->unit = (MenuUnitEquipmentSourcePrefixView *)sortedUnits[entryIndex];
    entry->tileX = entryIndex % 6;
    entry->tileY = (entryIndex / 6) * 2 + 2;
    if (entry->unit != 0) {
        s32 equipmentSlotIndex = 0;
        goto c3;
b3:
        entry->equipmentItemIdsSnapshot[equipmentSlotIndex] = entry->unit->equipmentItemIds[equipmentSlotIndex];
        equipmentSlotIndex++;
c3:
        if (equipmentSlotIndex < 5) goto b3;
        entry->rAbilityIdSnapshot = Unit_GetProperty(entry->unit, 0x28);
        entry->pAbilityIdSnapshot = Unit_GetProperty(entry->unit, 0x29);
    }
    entryIndex++;
    entry++;
c2:
    if (entryIndex < listContext->entryCount) goto b2;
    if (PartyMenu_GetEntryMode() == 1) {
        MenuUnitListBuildEntryView *extraEntry = (MenuUnitListBuildEntryView *)((u8 *)listContext->entries + listContext->entryCount * 0x70);
        extraEntry->unit = (MenuUnitEquipmentSourcePrefixView *)listContext->b24;
        extraEntry->tileX = 0;
        extraEntry->tileY = 0;
        listContext->extraEntry = extraEntry;
        listContext->selectedEntryIndex = listContext->entryCount;
        listContext->entryCount = listContext->entryCount + 1;
    }
    ItemInfo_SetUnit(*(void **)((u8 *)listContext->entries + listContext->selectedEntryIndex * 0x70));
    ItemInfo_ShowEquipment(-1);
    listContext->spriteCreationCursor = 0;
    if (requestedBatchSpan > listContext->entryCount) requestedBatchSpan = listContext->entryCount;
    listContext->spriteCreationBatchSpan = requestedBatchSpan;
}
