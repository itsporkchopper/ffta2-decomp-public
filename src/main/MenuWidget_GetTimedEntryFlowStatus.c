#include "types.h"
extern u8 *gMenuWidgetTimedEntryFlowState;
u32 MenuWidget_GetTimedEntryFlowStatus(void)
{
    u8 *p = gMenuWidgetTimedEntryFlowState;
    if (p == 0) return 0;
    if (p[0x7c] != 0x19) return 3;
    return p[0x81];
}
