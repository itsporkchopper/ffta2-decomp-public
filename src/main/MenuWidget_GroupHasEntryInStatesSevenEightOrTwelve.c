#include "menu_widget_kinds.h"
extern s32 MenuWidget_BuildEntryGroupSummary(u32 entryId, MenuWidgetEntryGroupSummary *summary);
extern s32 MenuWidget_IsEntryInStatesSevenEightOrTwelve(u32 entryId);
s32 MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(u32 entryId)
{
    MenuWidgetEntryGroupSummary summary;
    u16 *entryIds;
    s32 entryCount;
    s32 i;
    entryCount = MenuWidget_BuildEntryGroupSummary(entryId, &summary);
    i = 0;
    entryIds = summary.entryIds;
    goto cond;
body:
    if (MenuWidget_IsEntryInStatesSevenEightOrTwelve(entryIds[i]) != 0) return 1;
    i++;
cond:
    if (i < entryCount) goto body;
    return 0;
}
