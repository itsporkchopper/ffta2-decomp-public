#include "types.h"
extern struct { u32 p; u32 f4; } gMenuWidgetDeferredCountdownEntryCount;
extern s32 MenuWidget_GetTextContentState(u32 id);
extern s32 MenuWidget_StateMatchesFilterMask(s32 r, u32 a);
s32 MenuWidget_CollectFilteredTextContentIds(u32 a, u8 *out, s32 max)
{
    s32 i;
    s32 n;
    i = n = 0;
    goto cond;
body:
    {
        s32 r = MenuWidget_GetTextContentState((u16)i);
        if (r == 0 || r == 2) {
            if (gMenuWidgetDeferredCountdownEntryCount.f4 != 0) goto next;
        }
        if (MenuWidget_StateMatchesFilterMask(r, a) == 0) goto next;
        if (out != 0) out[n] = i;
        n++;
        if (max != 0) {
            if (n == max) return n;
        }
    }
next:
    i++;
cond:
    if (i < 0x80) goto body;
    return n;
}
