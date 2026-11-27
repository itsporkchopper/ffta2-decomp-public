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
typedef struct { u8 pad[5]; u8 lo : 4; u8 f : 1; } AbilityListRowFlagsAccess;
typedef struct {
    s32 abilityGroupId : 8;
    u32 b1 : 8;
    u32 : 8;
    u32 p24 : 1;
    u32 p25 : 1;
    u32 z : 1;
    u32 w : 1;
    u32 u : 1;
} AbilityListQueryAccess;
typedef struct { u32 progressPointer; u16 abilityId; u8 pad[6]; } ItemAbilityLearningRowAccess;
typedef struct { AbilityListQueryAccess query; ItemAbilityLearningRowAccess rows[3]; } AbilityBuildScratch;

extern ItemInfoAbilityBuildAccess gItemInfoState;
extern u16 gItemInfoDetailCachedMessageIds[];
extern s16 data_02132c14[];
extern s16 data_02132c82[];
extern u32 gItemInfoDetailTextHandles[];
extern u32 gItemInfoDetailTextHandleSlot1, gItemInfoDetailTextHandleSlot2, gItemInfoDetailTextHandleSlot3, gItemInfoDetailTextHandleSlot4;
extern u32 gItemInfoDetailTextHandleSlot5, gItemInfoDetailTextHandleSlot6, gItemInfoDetailTextHandleSlot7, gItemInfoDetailTextHandleSlot8, gItemInfoDetailTextHandleSlot9;

extern u32 Unit_GetProperty(u32 o, u32 i);
extern void MenuText_UpdateCachedMessage(void *p, u32 v, s32 a, s32 b, s32 c, void *q, s32 d);
extern void ItemInfo_UpdateItemIcon(u32 a, u32 b, u32 c);
extern void MenuText_ClearCachedMessage(void *p, void *q);
extern u32 Unit_HasFixedLoadoutAbilityGroup(u32 o);
extern u32 ItemAbility_BuildLearningRows(u32 o, u32 h, u32 c, void *out);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ResourceHeap_Free(u32 a, void *p);
extern void *ResourceHeap_Alloc(u32 a, u32 n);
extern u32 Unit_BuildAbilityRows(u32 a, void *p, u32 o, void *f);
extern u32 Unit_GetAbilityProgressPointer(u32 o, u32 a, u32 b, u32 c, void *d, u32 e, u32 f);

void ItemInfo_RebuildDetailContent(u32 detailMode)
{
    s32 i;
    ItemAbilityLearningRowAccess *e;
    u16 *cachedMessageIds = gItemInfoDetailCachedMessageIds;
    s32 x, y;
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
        { u32 messageId = (u16)(unitItemIds[0] + 0x2af8); MenuText_UpdateCachedMessage(gItemInfoDetailTextHandles, messageId, data_02132c14[0x3e / 2], data_02132c14[0x40 / 2], 3, cachedMessageIds, 0); }
        ItemInfo_UpdateItemIcon(1, unitItemIds[0], 3);
        { u32 messageId = (u16)(unitItemIds[1] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot1, messageId, data_02132c14[0x3e / 2], data_02132c14[0x42 / 2], 3, cachedMessageIds + 1, 0); }
        ItemInfo_UpdateItemIcon(2, unitItemIds[1], 3);
        { u32 messageId = (u16)(unitItemIds[2] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot2, messageId, data_02132c14[0x3e / 2], data_02132c14[0x44 / 2], 3, cachedMessageIds + 2, 0); }
        ItemInfo_UpdateItemIcon(3, unitItemIds[2], 3);
        { u32 messageId = (u16)(unitItemIds[3] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot3, messageId, data_02132c14[0x3e / 2], data_02132c14[0x46 / 2], 3, cachedMessageIds + 3, 0); }
        ItemInfo_UpdateItemIcon(4, unitItemIds[3], 3);
        { u32 messageId = (u16)(unitItemIds[4] + 0x2af8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot4, messageId, data_02132c14[0x3e / 2], data_02132c14[0x48 / 2], 3, cachedMessageIds + 4, 0); }
        ItemInfo_UpdateItemIcon(5, unitItemIds[4], 3);
        { u32 messageId = (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0xa) + 0x7d0); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot5, messageId, data_02132c14[0x3e / 2], data_02132c14[0x4a / 2], 3, cachedMessageIds + 5, 0); }
        { u32 messageId = (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0xb) + 0x7d0); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot6, messageId, data_02132c14[0x3e / 2], data_02132c14[0x4c / 2], 3, cachedMessageIds + 6, 0); }
        if (Unit_HasFixedLoadoutAbilityGroup(gItemInfoState.unit) != 0) {
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot7, 0x826, data_02132c14[0x3e / 2], data_02132c14[0x4e / 2], 3, cachedMessageIds + 7, 0);
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot8, (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0x28) + 0xbb8), data_02132c14[0x3e / 2], data_02132c14[0x50 / 2], 3, cachedMessageIds + 8, 0);
            { u32 messageId = (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0x29) + 0xbb8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot9, messageId, data_02132c14[0x3e / 2], data_02132c14[0x52 / 2], 3, cachedMessageIds + 9, 0); }
        } else {
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot7, (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0x28) + 0xbb8), data_02132c14[0x3e / 2], data_02132c14[0x4e / 2], 3, cachedMessageIds + 7, 0);
            { u32 messageId = (u16)((u16)Unit_GetProperty(gItemInfoState.unit, 0x29) + 0xbb8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot8, messageId, data_02132c14[0x3e / 2], data_02132c14[0x50 / 2], 3, cachedMessageIds + 8, 0); }
            MenuText_ClearCachedMessage(&gItemInfoDetailTextHandleSlot9, cachedMessageIds + 9);
        }
        return;
    }
    case 2:
    case 3: {
        { u32 messageId = (u16)(gItemInfoState.itemId + 0x2af8); MenuText_UpdateCachedMessage(gItemInfoDetailTextHandles, messageId, data_02132c14[0x68 / 2], data_02132c14[0x6a / 2], 3, cachedMessageIds, 0); }
        ItemInfo_UpdateItemIcon(0, gItemInfoState.itemId, 3);
        learningRowCount = ItemAbility_BuildLearningRows(gItemInfoState.unit, gItemInfoState.itemId, 3, &buildScratch.rows[0]);
        i = 0;
        goto c2;
    b2:
        if (i < learningRowCount) {
            { u32 messageId = (u16)(buildScratch.rows[i].abilityId + 0xbb8); MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[i + 1], messageId, data_02132c14[0x6c / 2], data_02132c82[i], 3, cachedMessageIds + (i + 1), 0); }
        } else {
            MenuText_ClearCachedMessage(&gItemInfoDetailTextHandles[i + 1], cachedMessageIds + (i + 1));
        }
        i++;
    c2:
        if (i < 3) goto b2;
        return;
    }
    case 4: {
        MI_CpuFill8(&buildScratch.query, 0, 4);
        { ItemInfoAbilityBuildAccess *state = &gItemInfoState;
        buildScratch.query.p24 = 0;
        buildScratch.query.p25 = 0;
        buildScratch.query.b1 = 5;
        switch (state->abilityGroupSelector) {
        default:
            buildScratch.query.abilityGroupId = state->abilityGroupSelector;
            buildScratch.query.z = 0;
            buildScratch.query.w = 0;
            groupMessageId = (u16)(buildScratch.query.abilityGroupId + 0x7d0);
            break;
        case 0x60:
            buildScratch.query.abilityGroupId = Unit_GetProperty(gItemInfoState.unit, 0xa);
            buildScratch.query.z = 0;
            buildScratch.query.w = 0;
            groupMessageId = (u16)(buildScratch.query.abilityGroupId + 0x7d0);
            break;
        case 0x61:
            buildScratch.query.abilityGroupId = Unit_GetProperty(gItemInfoState.unit, 0xb);
            buildScratch.query.z = 0;
            buildScratch.query.w = 0;
            groupMessageId = (u16)(buildScratch.query.abilityGroupId + 0x7d0);
            break;
        case 0x62:
            buildScratch.query.abilityGroupId = 0x56;
            buildScratch.query.z = 0;
            buildScratch.query.w = 0;
            groupMessageId = (u16)(buildScratch.query.abilityGroupId + 0x7d0);
            break;
        case 0x63:
            buildScratch.query.z = 1;
            buildScratch.query.u = 1;
            buildScratch.query.w = 0;
            groupMessageId = (u16)(Unit_GetProperty(gItemInfoState.unit, 0x28) + 0xbb8);
            break;
        case 0x64:
            buildScratch.query.u = 1;
            buildScratch.query.z = 0;
            buildScratch.query.w = 1;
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
        i = 0;
        goto c4;
    b4:
        {
            unit = gItemInfoState.unit;
            abilityRow = &gItemInfoState.abilityRows[i];
            entryIndex = abilityRow->entryIndex;
            abilityId = gItemInfoState.abilityRows[i].abilityId;
            unitType = Unit_GetProperty(unit, 6);
            gItemInfoState.abilityProgressPointers[i] = Unit_GetAbilityProgressPointer(unit, abilityId, entryIndex, unitType & 0xff, &gItemInfoState.abilityProgressLimits[i], 0, 1);
        }
        i++;
    c4:
        if (i < gItemInfoState.abilityRowCount) goto b4;
        i = 0;
        goto c5;
    b5:
        {
            rowIndex = gItemInfoState.pageIndex * 6 + i;
            abilityRow = &gItemInfoState.abilityRows[rowIndex];
            if (rowIndex < gItemInfoState.abilityRowCount) {
                abilityMessageId = (u16)(abilityRow->abilityId + 0xbb8);
            } else {
                MenuText_ClearCachedMessage(&gItemInfoDetailTextHandles[i], cachedMessageIds + i);
                goto n5;
            }
            switch (i) {
            case 0: x = data_02132c14[0x8c / 2]; y = data_02132c14[0x8e / 2]; break;
            case 1: x = data_02132c14[0x90 / 2]; y = data_02132c14[0x8e / 2]; break;
            case 2: x = data_02132c14[0x8c / 2]; y = data_02132c14[0x92 / 2]; break;
            case 3: x = data_02132c14[0x90 / 2]; y = data_02132c14[0x92 / 2]; break;
            case 4: x = data_02132c14[0x8c / 2]; y = data_02132c14[0x94 / 2]; break;
            case 5: x = data_02132c14[0x90 / 2]; y = data_02132c14[0x94 / 2]; break;
            }
            if (((AbilityListRowFlagsAccess *)abilityRow)->f == 0)
                MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[i], abilityMessageId, x, y, 3, cachedMessageIds + i, 0);
            else
                MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[i], abilityMessageId, x, y, 3, cachedMessageIds + i, 4);
        }
    n5:
        i++;
    c5:
        if (i < 6) goto b5;
        MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandleSlot6, groupMessageId, data_02132c14[0x88 / 2], data_02132c14[0x8a / 2], 3, cachedMessageIds + 6, 0);
        break;
    }
    }
}
