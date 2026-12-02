#include "entry_data.h"
#include "entry_state.h"
typedef struct { u16 id; u8 mappingSelector, setMapping; } PendingEntryMappingUpdate;
typedef struct { u8 p[3]; u8 count; PendingEntryMappingUpdate updates[4]; } PendingEntryMappingQueue;
extern u8 *SaveData_GetMainBlock(void);
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern u32 MenuWidget_ExpandEntryMappingSelector(u32 mappingSelector, u16 *out);
extern u32 MenuWidget_FindFirstEntryMappedToValue(u32 locationNodeId, s32 flag);
extern void SaveData_SetByteVariable(u16 variableIndex, u32 value);
extern void SaveData_SetFlag(u16 flagIndex, u32 flagValue);
#pragma opt_loop_invariants off
void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 entryId, u32 mappingSelector, s32 setMapping)
{
    PendingEntryMappingQueue *pendingQueue = (PendingEntryMappingQueue *)(SaveData_GetMainBlock() + 0x3390);
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    u32 locationNodeId;
    u16 byteVariableIndex;
    u16 locationNodeIds[6];
    u16 flagIndex;
    u32 locationNodeCount;
    u32 firstMappedEntryId;
    u32 k;
    if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) == 0) {
        u32 pendingCount = pendingQueue->count;
        PendingEntryMappingUpdate *pendingUpdates;
        if (pendingCount >= 4) return;
        pendingUpdates = pendingQueue->updates;
        *(u16 *)((u8 *)pendingUpdates + pendingCount * 4) = entryId;
        pendingUpdates[pendingCount].mappingSelector = mappingSelector;
        pendingUpdates[pendingCount].setMapping = setMapping;
        pendingQueue->count++;
        return;
    }
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    if (setMapping != 0) {
        if (savedEntryRecord->mappingSelector != 0) MenuWidget_UpdateEntryMappedFlagsAndBytes(entryId, mappingSelector, 0);
    } else {
        savedEntryRecord->mappingSelector = 0;
    }
    locationNodeCount = MenuWidget_ExpandEntryMappingSelector(mappingSelector, locationNodeIds);
    k = 0;
    goto c0;
b0:
    locationNodeId = locationNodeIds[k];
    byteVariableIndex = locationNodeId + 0xe4;
    flagIndex = locationNodeId + 0x58d;
    firstMappedEntryId = MenuWidget_FindFirstEntryMappedToValue(locationNodeId, 1);
    if (setMapping != 0) {
        if (entryId < firstMappedEntryId) {
            SaveData_SetByteVariable(byteVariableIndex, SystemData_GetMenuEntryDefinition(entryId)->mappedByteValue);
            SaveData_SetFlag(flagIndex, 1);
        }
    } else if (firstMappedEntryId == 0xffff) {
        SaveData_SetByteVariable(byteVariableIndex, 0);
        SaveData_SetFlag(flagIndex, 0);
    } else {
        SaveData_SetByteVariable(byteVariableIndex, SystemData_GetMenuEntryDefinition(firstMappedEntryId)->mappedByteValue);
        SaveData_SetFlag(flagIndex, 1);
    }
    k++;
c0:
    if ((s32)k < (s32)locationNodeCount) goto b0;
    if (setMapping != 0) savedEntryRecord->mappingSelector = mappingSelector;
}
