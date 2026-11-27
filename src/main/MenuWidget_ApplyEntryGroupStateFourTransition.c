#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 st : 4; u8 m : 3; u8 pad : 1; u8 b1, b2, b3; } R;
typedef struct { u8 b0, b1; u16 h2; u16 l[8]; s32 f0 : 1; s32 f1 : 1; u8 b18; } W;
typedef struct { u8 type; } T;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern s32 MenuWidget_IsEntryStateFour(R *r);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(R *r);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, W *w);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 id, u32 v, s32 f);
extern void MenuWidget_TransitionEntryState(u32 id, u32 a, u32 b);
extern void MenuWidget_PackEntryGroupSaveOperations(u32 id, void *buf);
extern void MenuWidget_ApplyPackedEntryGroupSaveOperations(void *buf, s32 f);
extern void MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(u32 id, s32 v);
void MenuWidget_ApplyEntryGroupStateFourTransition(u32 id)
{
    W w;
    u8 buf[0x24];
    u16 *p;
    T *t;
    R *r;
    s32 n, k;
    MenuWidget_GetSavedEntryRecord(id);
    t = SystemData_GetMenuEntryDefinition(id);
    n = MenuWidget_BuildEntryGroupSummaryFromRecords(id, &w);
    k = 0;
    p = w.l;
    goto c0;
b0:
    r = MenuWidget_GetSavedEntryRecord(p[k]);
    if (MenuWidget_IsEntryStateFour(r) == 0) {
        if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(r) == 0) MenuWidget_UpdateEntryMappedFlagsAndBytes(p[k], r->b3, 0);
        MenuWidget_TransitionEntryState(p[k], 4, 0);
        r->m = 4;
        if (w.h2 == p[k]) {
            MenuWidget_PackEntryGroupSaveOperations(w.h2, buf);
            MenuWidget_ApplyPackedEntryGroupSaveOperations(buf, 0);
        }
    }
    k++;
c0:
    if (k < n) goto b0;
    if (t->type != 3) return;
    MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(id, 0);
}
