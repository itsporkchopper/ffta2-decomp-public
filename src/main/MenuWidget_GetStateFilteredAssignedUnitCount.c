#include "types.h"
extern struct { s8 stateFilteredAssignedUnitCount; u8 pad; s16 h2; u16 h4; } gMenuWidgetEntryResultCountersAndLastEntryId;
extern void MenuWidget_RecountStateFilteredAssignedUnits(void);
u32 MenuWidget_GetStateFilteredAssignedUnitCount(void)
{
    if (gMenuWidgetEntryResultCountersAndLastEntryId.stateFilteredAssignedUnitCount == -1) {
        MenuWidget_RecountStateFilteredAssignedUnits();
        if (gMenuWidgetEntryResultCountersAndLastEntryId.stateFilteredAssignedUnitCount == -1) return 0;
    }
    return (u8)gMenuWidgetEntryResultCountersAndLastEntryId.stateFilteredAssignedUnitCount;
}
