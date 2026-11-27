#include "types.h"
extern void MenuWidget_GetSavedEntryRecord();
extern void MenuWidget_BuildEntryGroupSummaryFromRecords(u32, void *);
extern void MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(u32, s32);
void MenuWidget_ApplyEntryGroupResultCountdown(u32 x)
{
    u8 buf[0x1c];
    s32 r;
    MenuWidget_GetSavedEntryRecord();
    r = 0;
    MenuWidget_BuildEntryGroupSummaryFromRecords(x, buf);
    if (buf[0x18] != 2) {
        if (buf[0x18] != 3) goto no;
    }
    r = 1;
no:
    MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(x, r);
}
