#include "types.h"
extern struct { u8 *p; u8 *q; } gMenuWidgetTimedEntryFlowState;
extern s32 MenuWidget_FindPackedChoiceTypeByKey(u8 *, u32);
void MenuWidget_SetHostListViewByChoiceKey(u32 a, u32 b)
{
    s32 r;
    if (gMenuWidgetTimedEntryFlowState.p == 0) return;
    if (a >= 6 || b >= 7) return;
    r = MenuWidget_FindPackedChoiceTypeByKey(gMenuWidgetTimedEntryFlowState.p + 0x88, a);
    if (r == 5) return;
    (gMenuWidgetTimedEntryFlowState.q + r)[6] = b;
}
