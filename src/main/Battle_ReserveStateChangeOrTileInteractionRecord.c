#include "assert_size.h"
#include "types.h"

typedef struct { u8 b[0x18]; } StateChangeOrTileInteractionRecord;
typedef struct {
    s16 reservedFollowupRecordCount;
    s16 reservedRecordCount;
    u8 pad[0x194];
    StateChangeOrTileInteractionRecord records[24];
} StateChangeAndFollowupContextView;
SYSTEM_DATA_ASSERT_SIZE(StateChangeAndFollowupContextView, 0x3d8);

void *Battle_ReserveStateChangeOrTileInteractionRecord(StateChangeAndFollowupContextView *stateChangeAndFollowupContext)
{
    s16 recordIndex = stateChangeAndFollowupContext->reservedRecordCount;
    stateChangeAndFollowupContext->reservedRecordCount = recordIndex + 1;
    return &stateChangeAndFollowupContext->records[recordIndex];
}
