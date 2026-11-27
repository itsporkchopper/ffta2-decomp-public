#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 b0, b1; u16 h2; u16 l[8]; s32 f0 : 1; s32 f1 : 1; u8 b18; } W;
extern void *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, W *w);
extern void MenuWidget_ApplyEntryDayCountdown(u32 id, s32 v);
extern void MenuWidget_ClearEntryUnitAssignments(u32 id);
extern void MenuWidget_TransitionEntryState(u32 id, u32 a, u32 b);
void MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(u32 id, s32 v)
{
    W w;
    u16 *p;
    s32 n, k;
    MenuWidget_GetSavedEntryRecord(id);
    n = MenuWidget_BuildEntryGroupSummaryFromRecords(id, &w);
    if (id != w.h2) return;
    MenuWidget_ApplyEntryDayCountdown(id, v);
    k = 0;
    goto c0;
b0:
    p = w.l;
    MenuWidget_ClearEntryUnitAssignments(p[k]);
    if (id != p[k]) MenuWidget_TransitionEntryState(p[k], 0, 0);
    k++;
c0:
    if (k < n) goto b0;
}
