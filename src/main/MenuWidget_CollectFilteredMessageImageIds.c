#pragma opt_common_subs off
#include "entry_data.h"
extern struct { u32 p; u32 f4; u32 messageImageListBuiltFlag; } gMenuWidgetDeferredCountdownEntryCount;
extern s32 MenuWidget_GetMessageImageState(u32 messageImageId);
extern s32 MenuWidget_StateMatchesFilterMask(s32 entryState, u32 filterMask);
s32 MenuWidget_CollectFilteredMessageImageIds(u32 filterMask, u8 *messageImageIdsOut, s32 maxCount)
{
    u32 fl;
    s32 i;
    u32 requireCategoryFour;
    s32 collectedCount;
    i = collectedCount = 0;
    fl = filterMask;
    fl = fl & 0x80000000;
    requireCategoryFour = fl;
    goto cond;
body:
    {
        s32 messageImageState = MenuWidget_GetMessageImageState((u16)i);
        if (messageImageState == 0 || messageImageState == 2) {
            if (gMenuWidgetDeferredCountdownEntryCount.messageImageListBuiltFlag != 0) goto next;
        }
        if (MenuWidget_StateMatchesFilterMask(messageImageState, filterMask) == 0) goto next;
        if (requireCategoryFour != 0) {
            if (SystemData_GetMenuMessageImageRecord((u16)i)->category != 4) goto next;
        }
        if (messageImageIdsOut != 0) messageImageIdsOut[collectedCount] = i;
        collectedCount++;
        if (maxCount != 0) {
            if (collectedCount == maxCount) return collectedCount;
        }
    }
next:
    i++;
cond:
    if (i < 0x80) goto body;
    return collectedCount;
}
