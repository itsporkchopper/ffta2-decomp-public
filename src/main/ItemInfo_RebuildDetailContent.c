#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct { u16 abilityId; u16 entryIndex; u8 costOrItemCount; u8 rowFlags; u8 e[2]; } AbilityListRowAccess;
typedef struct {
    u8 pageIndex;
    u8 pageCount;
    u16 abilityRowCount;
    u16 itemId;
    u8 pad6[0xa];
    u32 *abilityProgressPointers;
    u32 unit;
    u32 *abilityProgressLimits;
    s32 abilityGroupSelector;
    u32 f20;
    AbilityListRowAccess *abilityRows;
} ItemInfoAbilityBuildAccess;
typedef struct { u8 pad[5]; u8 lo : 4; u8 useAlternateTextPalette : 1; } AbilityListRowFlagsAccess;
typedef struct {
    s32 abilityGroupId : 8;
    u32 learningFilterFlags : 8;
    u32 : 8;
    u32 p24 : 1;
    u32 p25 : 1;
    u32 useRAbilityRows : 1;
    u32 usePAbilityRows : 1;
    u32 includeUnequippedRAndPAbilities : 1;
} AbilityListQueryAccess;
typedef struct { u32 progressPointer; u16 abilityId; u8 pad[6]; } ItemAbilityLearningRowAccess;
typedef struct { AbilityListQueryAccess query; ItemAbilityLearningRowAccess rows[3]; } AbilityBuildScratch;

extern ItemInfoAbilityBuildAccess gItemInfoState;
extern u16 gItemInfoDetailCachedMessageIds[];
extern s16 gItemInfoViewLayoutPrefix[];
extern s16 gItemInfoDetailAbilityTextYsAndIconX[];
extern u32 gItemInfoDetailTextHandles[];
extern u32 gItemInfoDetailTextHandleSlot1, gItemInfoDetailTextHandleSlot2, gItemInfoDetailTextHandleSlot3, gItemInfoDetailTextHandleSlot4;
extern u32 gItemInfoDetailTextHandleSlot5, gItemInfoDetailTextHandleSlot6, gItemInfoDetailTextHandleSlot7, gItemInfoDetailTextHandleSlot8, gItemInfoDetailTextHandleSlot9;

extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void MenuText_UpdateCachedMessage(void *textObjectId, u32 messageId, s32 textX, s32 textY, s32 bgIndex, void *cachedMessageId, s32 fontPaletteIndex);
extern void ItemInfo_UpdateItemIcon(u32 iconSlot, u32 itemId, u32 bgIndex);
extern void MenuText_ClearCachedMessage(void *textObjectId, void *cachedMessageId);
extern u32 Unit_HasFixedLoadoutAbilityGroup(u32 unit);
extern u32 ItemAbility_BuildLearningRows(u32 unit, u32 itemId, u32 clearRowCount, void *learningRows);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void ResourceHeap_Free(u32 heapId, void *allocation);
extern void *ResourceHeap_Alloc(u32 heapId, u32 byteCount);
extern u32 Unit_BuildAbilityRows(u32 rowCapacity, void *outputRows, u32 unit, void *query);
extern u32 Unit_GetAbilityProgressPointer(u32 unit, u32 abilityId, u32 entryIndex, u32 unitType, void *learningLimitOutput, u32 e, u32 f);

void ItemInfo_RebuildDetailContent(u32 detailMode)
{
    s32 listRowIndex;
    ItemAbilityLearningRowAccess *e;
    u16 *cachedMessageIds = gItemInfoDetailCachedMessageIds;
    s32 abilityTextX, abilityTextY;
    u32 unitType, abilityMessageId;
    AbilityBuildScratch buildScratch;
    u16 groupMessageId;
    s32 learningRowCount;
    AbilityListRowAccess *abilityRow;
    s32 rowIndex;
    u32 unit, abilityId, entryIndex;
    u16 *unitItemIds;
    switch (detailMode) {
    case 0:
        break;
    case 1: {
        if (gItemInfoState.unit == 0) return;
        unitItemIds = (u16 *)Unit_GetProperty(gItemInfoState.unit, 0x25);
        { u32 messageId = (u16)(unitItemIds[0] + 0x2af8); MenuText_UpdateCachedMessage(gItemInfoDetailTextHandles, messageId, gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x40 / 2], 3, cachedMessageIds, 0); }
        ItemInfo_UpdateItemIcon(1, unitItemIds[0], 3);
        { u32 messageId = (u16)(unitItemIds[1] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot1, messageId, gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x42 / 2], 3, cachedMessageIds + 1, 0); }
        ItemInfo_UpdateItemIcon(2, unitItemIds[1], 3);
        { u32 messageId = (u16)(unitItemIds[2] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot2, messageId, gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x44 / 2], 3, cachedMessageIds + 2, 0); }
        ItemInfo_UpdateItemIcon(3, unitItemIds[2], 3);
        { u32 messageId = (u16)(unitItemIds[3] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot3, messageId, gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x46 / 2], 3, cachedMessageIds + 3, 0); }
        ItemInfo_UpdateItemIcon(4, unitItemIds[3], 3);
        { u32 messageId = (u16)(unitItemIds[4] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot4, messageId, gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x48 / 2], 3, cachedMessageIds + 4, 0); }
        ItemInfo_UpdateItemIcon(5, unitItemIds[4], 3);
        { u32 messageId = (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0xa) + 0x7d0); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot5, messageId, gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x4a / 2], 3, cachedMessageIds + 5, 0); }
        { u32 messageId = (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0xb) + 0x7d0); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot6, messageId, gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x4c / 2], 3, cachedMessageIds + 6, 0); }
        if (Unit_HasFixedLoadoutAbilityGroup(gItemInfoState.unit) != 0) {
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot7, 0x826, gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x4e / 2], 3, cachedMessageIds + 7, 0);
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot8, (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0x28) + 0xbb8), gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x50 / 2], 3, cachedMessageIds + 8, 0);
            { u32 messageId = (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0x29) + 0xbb8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot9, messageId, gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x52 / 2], 3, cachedMessageIds + 9, 0); }
        } else {
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot7, (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0x28) + 0xbb8), gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x4e / 2], 3, cachedMessageIds + 7, 0);
            { u32 messageId = (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0x29) + 0xbb8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot8, messageId, gItemInfoViewLayoutPrefix[0x3e / 2], gItemInfoViewLayoutPrefix[0x50 / 2], 3, cachedMessageIds + 8, 0); }
            MenuText_ClearCachedMessage(&gItemInfoDetailTextHandleSlot9, cachedMessageIds + 9);
        }
        return;
    }
    case 2:
    case 3: {
        { u32 messageId = (u16)(gItemInfoState.itemId + 0x2af8); MenuText_UpdateCachedMessage(gItemInfoDetailTextHandles, messageId, gItemInfoViewLayoutPrefix[0x68 / 2], gItemInfoViewLayoutPrefix[0x6a / 2], 3, cachedMessageIds, 0); }
        ItemInfo_UpdateItemIcon(0, gItemInfoState.itemId, 3);
        learningRowCount = ItemAbility_BuildLearningRows(gItemInfoState.unit, gItemInfoState.itemId, 3, &buildScratch.rows[0]);
        listRowIndex = 0;
        goto c2;
    b2:
        if (listRowIndex < learningRowCount) {
            { u32 messageId = (u16)(buildScratch.rows[listRowIndex].abilityId + 0xbb8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[listRowIndex + 1], messageId, gItemInfoViewLayoutPrefix[0x6c / 2], gItemInfoDetailAbilityTextYsAndIconX[listRowIndex], 3, cachedMessageIds + (listRowIndex + 1), 0); }
        } else {
            MenuText_ClearCachedMessage(&gItemInfoDetailTextHandles[listRowIndex + 1], cachedMessageIds + (listRowIndex + 1));
        }
        listRowIndex++;
    c2:
        if (listRowIndex < 3) goto b2;
        return;
    }
    case 4: {
        MI_CpuFill8(&buildScratch.query, 0, 4);
        { ItemInfoAbilityBuildAccess *abilityBuildState = &gItemInfoState;
        buildScratch.query.p24 = 0;
        buildScratch.query.p25 = 0;
        buildScratch.query.learningFilterFlags = 5;
        switch (abilityBuildState->abilityGroupSelector) {
        default:
            buildScratch.query.abilityGroupId = abilityBuildState->abilityGroupSelector;
            buildScratch.query.useRAbilityRows = 0;
            buildScratch.query.usePAbilityRows = 0;
            groupMessageId = (u16)(buildScratch.query.abilityGroupId + 0x7d0);
            break;
        case 0x60:
            buildScratch.query.abilityGroupId = Unit_GetProperty(gItemInfoState.unit, 0xa);
            buildScratch.query.useRAbilityRows = 0;
            buildScratch.query.usePAbilityRows = 0;
            groupMessageId = (u16)(buildScratch.query.abilityGroupId + 0x7d0);
            break;
        case 0x61:
            buildScratch.query.abilityGroupId = Unit_GetProperty(gItemInfoState.unit, 0xb);
            buildScratch.query.useRAbilityRows = 0;
            buildScratch.query.usePAbilityRows = 0;
            groupMessageId = (u16)(buildScratch.query.abilityGroupId + 0x7d0);
            break;
        case 0x62:
            buildScratch.query.abilityGroupId = 0x56;
            buildScratch.query.useRAbilityRows = 0;
            buildScratch.query.usePAbilityRows = 0;
            groupMessageId = (u16)(buildScratch.query.abilityGroupId + 0x7d0);
            break;
        case 0x63:
            buildScratch.query.useRAbilityRows = 1;
            buildScratch.query.includeUnequippedRAndPAbilities = 1;
            buildScratch.query.usePAbilityRows = 0;
            groupMessageId = (u16)(Unit_GetProperty(gItemInfoState.unit, 0x28) + 0xbb8);
            break;
        case 0x64:
            buildScratch.query.includeUnequippedRAndPAbilities = 1;
            buildScratch.query.useRAbilityRows = 0;
            buildScratch.query.usePAbilityRows = 1;
            groupMessageId = (u16)(Unit_GetProperty(gItemInfoState.unit, 0x29) + 0xbb8);
            break;
        }
        }
        if (gItemInfoState.abilityRows) ResourceHeap_Free(4, gItemInfoState.abilityRows);
        gItemInfoState.abilityRows = ResourceHeap_Alloc(4, 0x100);
        gItemInfoState.abilityRowCount = Unit_BuildAbilityRows(0x20, gItemInfoState.abilityRows, gItemInfoState.unit, &buildScratch.query);
        if (gItemInfoState.abilityRowCount <= 6) gItemInfoState.pageCount = 1;
        else gItemInfoState.pageCount = (gItemInfoState.abilityRowCount - 1) / 6 + 1;
        if (gItemInfoState.abilityProgressPointers) ResourceHeap_Free(4, gItemInfoState.abilityProgressPointers);
        gItemInfoState.abilityProgressPointers = ResourceHeap_Alloc(4, 0x80);
        MI_CpuFill8(gItemInfoState.abilityProgressPointers, 0, 0x80);
        if (gItemInfoState.abilityProgressLimits) ResourceHeap_Free(4, gItemInfoState.abilityProgressLimits);
        gItemInfoState.abilityProgressLimits = ResourceHeap_Alloc(4, 0x80);
        listRowIndex = 0;
        goto c4;
    b4:
        {
            unit = gItemInfoState.unit;
            abilityRow = &gItemInfoState.abilityRows[listRowIndex];
            entryIndex = abilityRow->entryIndex;
            abilityId = gItemInfoState.abilityRows[listRowIndex].abilityId;
            unitType = Unit_GetProperty(unit, 6);
            gItemInfoState.abilityProgressPointers[listRowIndex] = Unit_GetAbilityProgressPointer(unit, abilityId, entryIndex, unitType & 0xff, &gItemInfoState.abilityProgressLimits[listRowIndex], 0, 1);
        }
        listRowIndex++;
    c4:
        if (listRowIndex < gItemInfoState.abilityRowCount) goto b4;
        listRowIndex = 0;
        goto c5;
    b5:
        {
            rowIndex = gItemInfoState.pageIndex * 6 + listRowIndex;
            abilityRow = &gItemInfoState.abilityRows[rowIndex];
            if (rowIndex < gItemInfoState.abilityRowCount) {
                abilityMessageId = (u16)(abilityRow->abilityId + 0xbb8);
            } else {
                MenuText_ClearCachedMessage(&gItemInfoDetailTextHandles[listRowIndex], cachedMessageIds + listRowIndex);
                goto n5;
            }
            switch (listRowIndex) {
            case 0: abilityTextX = gItemInfoViewLayoutPrefix[0x8c / 2]; abilityTextY = gItemInfoViewLayoutPrefix[0x8e / 2]; break;
            case 1: abilityTextX = gItemInfoViewLayoutPrefix[0x90 / 2]; abilityTextY = gItemInfoViewLayoutPrefix[0x8e / 2]; break;
            case 2: abilityTextX = gItemInfoViewLayoutPrefix[0x8c / 2]; abilityTextY = gItemInfoViewLayoutPrefix[0x92 / 2]; break;
            case 3: abilityTextX = gItemInfoViewLayoutPrefix[0x90 / 2]; abilityTextY = gItemInfoViewLayoutPrefix[0x92 / 2]; break;
            case 4: abilityTextX = gItemInfoViewLayoutPrefix[0x8c / 2]; abilityTextY = gItemInfoViewLayoutPrefix[0x94 / 2]; break;
            case 5: abilityTextX = gItemInfoViewLayoutPrefix[0x90 / 2]; abilityTextY = gItemInfoViewLayoutPrefix[0x94 / 2]; break;
            }
            if (((AbilityListRowFlagsAccess *)abilityRow)->useAlternateTextPalette == 0)
                MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[listRowIndex], abilityMessageId, abilityTextX, abilityTextY, 3, cachedMessageIds + listRowIndex, 0);
            else
                MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[listRowIndex], abilityMessageId, abilityTextX, abilityTextY, 3, cachedMessageIds + listRowIndex, 4);
        }
    n5:
        listRowIndex++;
    c5:
        if (listRowIndex < 6) goto b5;
        MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot6, groupMessageId, gItemInfoViewLayoutPrefix[0x88 / 2], gItemInfoViewLayoutPrefix[0x8a / 2], 3, cachedMessageIds + 6, 0);
        break;
    }
    }
}
