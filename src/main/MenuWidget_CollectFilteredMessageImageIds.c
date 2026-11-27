#pragma opt_common_subs off
#include "types.h"
typedef struct { u8 p[4]; u8 b4; } C;
extern struct { u32 p; u32 f4; u32 f8; } gMenuWidgetDeferredCountdownEntryCount;
extern s32 MenuWidget_GetMessageImageState(u32 id);
extern s32 MenuWidget_StateMatchesFilterMask(s32 r, u32 a);
extern C *SystemData_GetMenuMessageImageRecord(u32 id);
s32 MenuWidget_CollectFilteredMessageImageIds(u32 a, u8 *out, s32 max)
{
    u32 fl;
    s32 i;
    u32 filter;
    s32 n;
    i = n = 0;
    fl = a;
    fl = fl & 0x80000000;
    filter = fl;
    goto cond;
body:
    {
        s32 r = MenuWidget_GetMessageImageState((u16)i);
        if (r == 0 || r == 2) {
            if (gMenuWidgetDeferredCountdownEntryCount.f8 != 0) goto next;
        }
        if (MenuWidget_StateMatchesFilterMask(r, a) == 0) goto next;
        if (filter != 0) {
            if (SystemData_GetMenuMessageImageRecord((u16)i)->b4 != 4) goto next;
        }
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
