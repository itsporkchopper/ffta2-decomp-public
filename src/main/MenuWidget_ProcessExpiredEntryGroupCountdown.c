#include "types.h"

#pragma opt_strength_reduction off
typedef struct { u8 p[3]; u8 b3; } R;
typedef struct { u16 h0, h2; u16 l[8]; s32 f0 : 1; s32 f1 : 1; u8 b18; } W;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(R *r);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, W *w);
extern void MenuWidget_TransitionEntryState(u32 id, u32 a, u32 b);
extern void MenuWidget_ApplyEntryGroupStateSaveOperations(u32 id);
void MenuWidget_ProcessExpiredEntryGroupCountdown(u32 id, s32 flag)
{
    W w;
    u16 *p; s32 n, k;
    MenuWidget_GetSavedEntryRecord(id)->b3 = 0;
    MenuWidget_TransitionEntryState(id, 0xc, 0);
    n = MenuWidget_BuildEntryGroupSummaryFromRecords(id, &w);
    if (w.f0 == 0) {
        k = 0;
        p = w.l;
        goto c;
b:
        if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidget_GetSavedEntryRecord(p[k])) != 0) MenuWidget_TransitionEntryState(p[k], 8, 0);
        k++;
c:
        if (k < n) goto b;
    }
    if (flag == 0) return;
    MenuWidget_ApplyEntryGroupStateSaveOperations(id);
}
