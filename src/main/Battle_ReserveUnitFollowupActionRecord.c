#include "assert_size.h"
#include "types.h"

typedef struct {
    s16 reservedFollowupRecordCount;
    u8 pad[0x16];
    u8 followupRecords[12][0x20];
} StateChangeAndFollowupContextPrefixView;
SYSTEM_DATA_ASSERT_SIZE(StateChangeAndFollowupContextPrefixView, 0x198);

void *Battle_ReserveUnitFollowupActionRecord(StateChangeAndFollowupContextPrefixView *stateChangeAndFollowupContext)
{
    s16 recordIndex = stateChangeAndFollowupContext->reservedFollowupRecordCount;
    stateChangeAndFollowupContext->reservedFollowupRecordCount = recordIndex + 1;
    return stateChangeAndFollowupContext->followupRecords[recordIndex];
}
