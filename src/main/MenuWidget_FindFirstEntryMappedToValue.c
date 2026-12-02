#include "entry_data.h"
#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern u32 MenuWidget_ExpandEntryMappingSelector(u32 mappingSelector, u16 *locationNodeIdsOut);
#pragma opt_common_subs off
u32 MenuWidget_FindFirstEntryMappedToValue(u32 locationNodeId, s32 skipLocationNodeCheck)
{
    u32 locationNodeCount;
    MenuEntryDefinition *entryDefinition;
    u16 locationNodeIds[6];
    u16 i;
    u32 k;
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    if (locationNodeId == 0) return 0xffff;
    i = 0;
    goto c0;
b0:
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(i);
    entryDefinition = SystemData_GetMenuEntryDefinition(i);
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(savedEntryRecord) == 0) {
        if (skipLocationNodeCheck != 0 || savedEntryRecord->mappingSelector == entryDefinition->locationNodeId) {
            locationNodeCount = MenuWidget_ExpandEntryMappingSelector(savedEntryRecord->mappingSelector, locationNodeIds);
            k = 0;
            goto c1;
b1:
            if (locationNodeId == locationNodeIds[k]) return i;
            k++;
c1:
            if ((s32)k < (s32)locationNodeCount) goto b1;
        }
    }
    i++;
c0:
    if (i < 0x200) goto b0;
    return 0xffff;
}
