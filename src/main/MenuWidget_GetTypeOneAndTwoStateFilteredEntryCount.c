#include "types.h"
extern struct { s8 b0; u8 pad; s16 typeOneAndTwoStateFilteredEntryCount; u16 h4; } gMenuWidgetEntryResultCountersAndLastEntryId;
extern void MenuWidget_RecountTypeOneAndTwoStateFilteredEntries(void);
u32 MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount(void)
{
    if (gMenuWidgetEntryResultCountersAndLastEntryId.typeOneAndTwoStateFilteredEntryCount == -1) {
        MenuWidget_RecountTypeOneAndTwoStateFilteredEntries();
        if (gMenuWidgetEntryResultCountersAndLastEntryId.typeOneAndTwoStateFilteredEntryCount == -1) return 0;
    }
    return (u16)gMenuWidgetEntryResultCountersAndLastEntryId.typeOneAndTwoStateFilteredEntryCount;
}
