#include "types.h"
extern struct { u8 *p; u8 *q; } gMenuWidgetTimedEntryFlowState;
extern s32 MenuWidget_FindPackedChoiceTypeByKey(u8 *, u32);
u32 MenuWidget_GetHostListView(u32 a)
{
    s32 r;
    if (gMenuWidgetTimedEntryFlowState.p == 0) return 0;
    if (a >= 6) return 0;
    r = MenuWidget_FindPackedChoiceTypeByKey(gMenuWidgetTimedEntryFlowState.p + 0x88, a);
    if (r == 5) return 0;
    return (gMenuWidgetTimedEntryFlowState.q + r)[6];
}
