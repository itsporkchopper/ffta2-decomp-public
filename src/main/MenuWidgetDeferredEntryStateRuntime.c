#include "entry_data.h"
#include "entry_state.h"

typedef struct {
    u16 entryId;
    u8 mappedFlags;
    u8 mappedByte;
} MenuWidgetDeferredEntryMappingUpdate;

extern u8 gMenuWidgetDeferredCountdownEntryCount;
extern u16 gMenuWidgetDeferredCountdownEntryIds[];
extern s16 gMenuWidgetEntryStateOrderCache[];
extern u8 gMenuWidgetEntryOrderCompactionPending[];
extern struct { u16 h0; u16 h2; u16 lastResultEntryId; } gMenuWidgetEntryResultCountersAndLastEntryId;

extern u8 *SaveData_GetMainBlock(void);
extern void SaveData_SetFlag(u32, s32);
extern void SaveData_PackSceneEntryParameters(void *, void *);
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(MenuWidgetSavedEntryRecord *);
extern s32 MenuWidget_HasEntryResultCodeTwoOrThree(MenuWidgetSavedEntryRecord *);
extern s32 MenuWidget_InitializeEntryGroupCountdown(u32 entryId, u32 storeEvaluationSummary);
extern void MenuWidget_AdvanceAllEntryCalendarStates(void);
extern void MenuWidget_RefreshEntryConditionState(u32 entryId);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 entryId, u32 mappingSelector, u32 setMapping);
extern void MenuWidget_CompactSavedEntryStateOrders(u32 i);
extern void MenuWidget_RecountTypeOneAndTwoStateFilteredEntries(void);
extern void MenuWidget_RecountStateFilteredAssignedUnits(void);
extern void MenuWidget_TransitionEntryState(u32, s32, void *);
extern void MenuWidget_ApplyPackedEntryGroupSaveOperations(void *, s32);
extern void MenuWidget_ProcessExpiredEntryGroupCountdown(u32 entryId, u32 applySaveOperations);
extern void ClanPub_ApplyEntrySlotObjectAssociations(u32 id, u32 arr, u32 n);
extern s32 MenuWidget_StartEntryCountdown(u32 entryId);
extern s32 MenuWidget_StartEntryGroupDayCountdown(u32 entryId, s32 skipStateCheck);
extern s32 MenuWidget_ApplyEntryGroupStateSaveOperations(u32 entryId);
extern s32 MenuWidget_ClearEntryUnitAssignments(u32 entryId);
extern void MenuWidget_ClearEntryGroupMappingsAndResetCountdown(u32 entryId);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void MenuWidget_ProcessDeferredEntryStateUpdates(void)
{
    u32 i;
    u8 *deferredUpdateBlock = SaveData_GetMainBlock() + 0x390 + 0x3000;
    u32 z;
    if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) == 0) return;
    i = 0;
    goto c0;
b0:
    gMenuWidgetEntryStateOrderCache[i] = -1;
    i++;
c0:
    if ((s32)i < 4) goto b0;
    if (gMenuWidgetDeferredCountdownEntryCount != 0) {
        i = 0;
        goto c1;
b1:
        MenuWidget_InitializeEntryGroupCountdown(gMenuWidgetDeferredCountdownEntryIds[i], 1);
        i++;
c1:
        if ((s32)i < gMenuWidgetDeferredCountdownEntryCount) goto b1;
        gMenuWidgetDeferredCountdownEntryCount = 0;
    }
    i = 0;
    if (deferredUpdateBlock[2] != 0) {
        goto c2;
b2:
        MenuWidget_AdvanceAllEntryCalendarStates();
        i++;
c2:
        if ((s32)i < deferredUpdateBlock[2]) goto b2;
        deferredUpdateBlock[2] = 0;
    } else {
        goto c3;
b3:
        MenuWidget_RefreshEntryConditionState((u16)i);
        i++;
c3:
        if ((s32)i < 0x200) goto b3;
    }
    if (deferredUpdateBlock[3] != 0) {
        MenuWidgetDeferredEntryMappingUpdate *mappingUpdates;
        i = 0;
        goto c4;
b4:
        mappingUpdates = (MenuWidgetDeferredEntryMappingUpdate *)(deferredUpdateBlock + 4);
        MenuWidget_UpdateEntryMappedFlagsAndBytes(mappingUpdates[i].entryId, mappingUpdates[i].mappedFlags, mappingUpdates[i].mappedByte);
        i++;
c4:
        if ((s32)i < deferredUpdateBlock[3]) goto b4;
        deferredUpdateBlock[3] = 0;
    }
    i = z = 0;
    goto c5;
b5:
    if (gMenuWidgetEntryOrderCompactionPending[i] != 0) {
        MenuWidget_CompactSavedEntryStateOrders((u8)i);
        gMenuWidgetEntryOrderCompactionPending[i] = z;
    }
    i++;
c5:
    if ((s32)i < 4) goto b5;
    MenuWidget_RecountTypeOneAndTwoStateFilteredEntries();
    MenuWidget_RecountStateFilteredAssignedUnits();
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset

void MenuWidget_RefreshAllEntryConditionStates(void)
{
    u32 i;
    if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) == 0) return;
    i = 0;
    goto cond;
body:
    MenuWidget_RefreshEntryConditionState((u16)i);
    i++;
cond:
    if ((s32)i < 0x200) goto body;
}

s32 MenuWidget_StartEntryCountdownThunk(u32 entryId)
{
    return MenuWidget_StartEntryCountdown(entryId);
}

s32 MenuWidget_StartEntryGroupDayCountdownThunk(u32 entryId, s32 skipStateCheck)
{
    return MenuWidget_StartEntryGroupDayCountdown(entryId, skipStateCheck);
}

s32 MenuWidget_InitializeEntryGroupCountdownForEvaluation(u32 entryId)
{
    return MenuWidget_InitializeEntryGroupCountdown(entryId, 0);
}

void MenuWidget_ExpireEntryGroupCountdownForEvaluation(u32 entryId, u8 resultCode)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    savedEntryRecord->countdown = 0;
    if (resultCode != 0) savedEntryRecord->resultCode = resultCode;
    MenuWidget_ProcessExpiredEntryGroupCountdown(entryId, 0);
}

s32 MenuWidget_ApplyEntryGroupStateSaveOperationsThunk(u32 entryId)
{
    return MenuWidget_ApplyEntryGroupStateSaveOperations(entryId);
}

void ClanPub_AssociateEntrySlotObjectsAndRefreshState(u32 entryId, u32 unitList, u32 unitCount)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    if (unitList == 0 || unitCount == 0) return;
    ClanPub_ApplyEntrySlotObjectAssociations(entryId, unitList, unitCount);
    if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) != 0) {
        MenuWidget_InitializeEntryGroupCountdown(entryId, 1);
        return;
    }
    gMenuWidgetDeferredCountdownEntryIds[gMenuWidgetDeferredCountdownEntryCount] = entryId;
    gMenuWidgetDeferredCountdownEntryCount++;
    if (savedEntryRecord->countdown <= 1) savedEntryRecord->countdown = 2;
}

void ClanPub_AssociateSlotObjectsWithEntry(u32 entryId, u32 slotObjects, u32 objectCount)
{
    ClanPub_ApplyEntrySlotObjectAssociations(entryId, slotObjects, objectCount);
}

s32 MenuWidget_ClearEntryUnitAssignmentsThunk(u32 entryId)
{
    return MenuWidget_ClearEntryUnitAssignments(entryId);
}

void MenuWidget_ClearEntryGroupMappingsAndResetCountdownThunk(u32 entryId)
{
    MenuWidget_ClearEntryGroupMappingsAndResetCountdown(entryId);
}

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
s32 MenuWidget_ApplyEntryGroupResult(u32 entryId, u16 *sceneEntryParameters, s32 useFirstOperationPair)
{
    u16 packedSceneParameters[0x12];
    u16 groupEntryIds[8];
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    s32 i;
    s32 go;
    u8 groupEntryCount;
    u32 groupEntryId;

    savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    go = 1;
    if (savedEntryRecord->state != 3) {
        return 0;
    }
    i = 0;
    goto c1;
b1:
    if (entryId == gMenuWidgetDeferredCountdownEntryIds[i]) {
        return 0;
    }
    i++;
c1:
    if (i < gMenuWidgetDeferredCountdownEntryCount) goto b1;
    if (sceneEntryParameters == 0) {
        if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) == 0) {
            return 0;
        }
        SaveData_PackSceneEntryParameters(packedSceneParameters, SystemData_GetMenuEntryDefinition(entryId));
        sceneEntryParameters = packedSceneParameters;
    }
    if (sceneEntryParameters[0] != 0) {
        groupEntryCount = 0;
        i = 0;
        goto c2;
b2:
        groupEntryId = sceneEntryParameters[i];
        if (groupEntryId == 0) {
            goto e2;
        }
        groupEntryIds[groupEntryCount] = groupEntryId;
        groupEntryCount++;
        i++;
c2:
        if (i < 8) goto b2;
e2:
        if ((((u8 *)sceneEntryParameters)[0x21] & 8) && entryId != sceneEntryParameters[0]) {
            go = 0;
        }
    } else {
        groupEntryIds[0] = entryId;
        groupEntryCount = 1;
    }
    if (go != 0) {
        MenuWidget_UpdateEntryMappedFlagsAndBytes(entryId, savedEntryRecord->mappingSelector, 0);
    }
    MenuWidget_TransitionEntryState(entryId, 0xa, sceneEntryParameters);
    gMenuWidgetEntryResultCountersAndLastEntryId.lastResultEntryId = entryId;
    savedEntryRecord->resultCode = (u8)(useFirstOperationPair != 0 ? 2 : 4);
    go = 0;
    i = 0;
    goto c3;
b3:
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(groupEntryIds[i]);
    if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(savedEntryRecord) == 0) {
        go = 1;
    } else if (MenuWidget_HasEntryResultCodeTwoOrThree(savedEntryRecord) == 0) {
        useFirstOperationPair = 0;
    }
    i++;
c3:
    if (i < groupEntryCount) goto b3;
    if (useFirstOperationPair != 0) {
        if (go != 0) {
            return 1;
        }
    } else {
        i = 0;
        goto c4;
b4:
        groupEntryId = groupEntryIds[i];
        savedEntryRecord = MenuWidget_GetSavedEntryRecord(groupEntryId);
        if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(savedEntryRecord) == 0) {
            go = 1;
            if ((((u8 *)sceneEntryParameters)[0x21] & 8) && sceneEntryParameters[0] != groupEntryId) {
                go = 0;
            }
            if (go != 0) {
                MenuWidget_UpdateEntryMappedFlagsAndBytes(groupEntryId, savedEntryRecord->mappingSelector, 0);
            }
            MenuWidget_TransitionEntryState(groupEntryId, 0xb, sceneEntryParameters);
            savedEntryRecord->resultCode = 4;
        }
        i++;
c4:
        if (i < groupEntryCount) goto b4;
    }
    if (groupEntryCount == 1) {
        MenuWidget_TransitionEntryState(groupEntryIds[0], 5, sceneEntryParameters);
    }
    MenuWidget_ApplyPackedEntryGroupSaveOperations(sceneEntryParameters, useFirstOperationPair);
    if (useFirstOperationPair != 0) {
        i = 0;
        goto c5;
b5:
        SaveData_SetFlag((u16)(groupEntryIds[i] + 0x2e0), 1);
        i++;
c5:
        if (i < groupEntryCount) goto b5;
    }
    return 1;
}
#pragma opt_loop_invariants reset
#pragma opt_lifetimes reset
