#include "types.h"
extern struct { u32 p; u32 textContentListGate; } gMenuWidgetDeferredCountdownEntryCount;
extern s32 MenuWidget_GetTextContentState(u32 textContentId);
extern s32 MenuWidget_StateMatchesFilterMask(s32 entryState, u32 filterMask);
s32 MenuWidget_CollectFilteredTextContentIds(u32 filterMask, u8 *textContentIdsOut, s32 maxCount)
{
    s32 i;
    s32 collectedCount;
    i = collectedCount = 0;
    goto cond;
body:
    {
        s32 textContentState = MenuWidget_GetTextContentState((u16)i);
        if (textContentState == 0 || textContentState == 2) {
            if (gMenuWidgetDeferredCountdownEntryCount.textContentListGate != 0) goto next;
        }
        if (MenuWidget_StateMatchesFilterMask(textContentState, filterMask) == 0) goto next;
        if (textContentIdsOut != 0) textContentIdsOut[collectedCount] = i;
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
