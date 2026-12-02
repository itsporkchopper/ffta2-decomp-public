#include "types.h"
typedef struct { u32 f0; u16 entryIds[8]; s32 b0 : 1; s32 fl : 1; u32 f18; } EntryGroupSummaryView;
extern s32 MenuWidget_BuildEntryGroupSummary(void *, EntryGroupSummaryView *);
extern u32 MenuWidget_GetLastResultEntryId(void);
extern s32 UnitList_CollectUnits(u32, u32, void *, u32);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
u32 UiWindow_SelectGroupedResultEntry(void *a)
{
    EntryGroupSummaryView groupSummary;
    u8 buf[0x18];
    s32 entryCount;
    s32 i;
    entryCount = MenuWidget_BuildEntryGroupSummary(a, &groupSummary);
    if (groupSummary.fl == 0) return 0xffff;
    {
        u32 lastResultEntryId = MenuWidget_GetLastResultEntryId();
        i = 0;
        goto c1;
b1:
        if (lastResultEntryId == *(u16 *)((u8 *)groupSummary.entryIds + (i << 1))) return lastResultEntryId;
        i++;
c1:
        if (i < entryCount) goto b1;
    }
    i = entryCount - 1;
    goto c2;
b2:
    if (UnitList_CollectUnits(1, *(u16 *)((u8 *)groupSummary.entryIds + (i << 1)), buf, 6) > 0) return *(u16 *)((u8 *)groupSummary.entryIds + (i << 1));
    i--;
c2:
    if (i >= 0) goto b2;
    return 0xffff;
}
