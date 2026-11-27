#include "types.h"
extern struct { s8 b0; u8 pad; s16 h2; u16 h4; } gMenuWidgetEntryResultCountersAndLastEntryId;
u32 MenuWidget_GetLastResultEntryId(void)
{
    return gMenuWidgetEntryResultCountersAndLastEntryId.h4;
}
