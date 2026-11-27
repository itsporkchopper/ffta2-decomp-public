#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 b0, b1; u16 h2; u16 l[8]; s32 f0 : 1; s32 f1 : 1; u8 b18; } W;
typedef struct { u8 type; } T;
extern void *MenuWidget_GetSavedEntryRecord(u32 id);
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(void *r);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, W *w);
extern void MenuWidget_ClearEntryMappingsAndApplyGroupSaveOperations(u32 id, s32 a, s32 b);
extern void MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(u32 id, s32 v);
void MenuWidget_ClearEntryGroupMappingsAndResetCountdown(u32 id)
{
    W w;
    u16 *p;
    s32 k;
    void *r;
    T *t;
    r = MenuWidget_GetSavedEntryRecord(id);
    t = SystemData_GetMenuEntryDefinition(id);
    if (MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(r) == 0 || t->type == 5) return;
    MenuWidget_BuildEntryGroupSummaryFromRecords(id, &w);
    k = 0;
    p = w.l;
    goto c0;
b0:
    MenuWidget_ClearEntryMappingsAndApplyGroupSaveOperations(p[k], 0, 1);
    k++;
c0:
    if (k < w.b1) goto b0;
    MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(id, 0);
}
