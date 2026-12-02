#include "entry_data.h"
#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 entryId, u32 mappingSelector, s32 setMapping);
extern void MenuWidget_PackEntryGroupSaveOperations(u32 entryId, void *packedOperations);
extern void MenuWidget_ApplyPackedEntryGroupSaveOperations(void *packedOperations, s32 useFirstOperationPair);
void MenuWidget_ClearEntryMappingsAndApplyGroupSaveOperations(u32 entryId, s32 useFirstOperationPair, s32 applySaveOperations)
{
    u8 packedOperations[0x24];
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    SystemData_GetMenuEntryDefinition(entryId);
    MenuWidget_UpdateEntryMappedFlagsAndBytes(entryId, savedEntryRecord->mappingSelector, 0);
    if (applySaveOperations == 0) return;
    MenuWidget_PackEntryGroupSaveOperations(entryId, packedOperations);
    MenuWidget_ApplyPackedEntryGroupSaveOperations(packedOperations, useFirstOperationPair);
}
