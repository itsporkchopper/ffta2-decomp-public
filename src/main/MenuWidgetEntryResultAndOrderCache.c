#include "types.h"

// linker-alias: gMenuWidgetEntryStateOrderCache gMenuWidgetEntryResultCountersAndLastEntryId 0x6 .data
// linker-alias: gMenuWidgetEntryStateOrderCacheUnreferencedStorage gMenuWidgetEntryResultCountersAndLastEntryId 0xe .data

typedef struct {
    s8 stateFilteredAssignedUnitCount;
    u8 reserved;
    s16 typeOneAndTwoStateFilteredEntryCount;
    u16 lastResultEntryId;
    s16 entryStateOrderCache[4];
    u8 orderCacheUnreferencedStorage[2];
} MenuWidgetEntryResultAndOrderCache;

MenuWidgetEntryResultAndOrderCache gMenuWidgetEntryResultCountersAndLastEntryId = {
    -1, 0, -1, 0xffff,
    { -1, -1, -1, -1 },
    { 0, 0 },
};
