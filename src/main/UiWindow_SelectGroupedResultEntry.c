#include "types.h"
typedef struct { u32 f0; u16 arr[8]; s32 b0 : 1; s32 fl : 1; u32 f18; } L;
extern s32 MenuWidget_BuildEntryGroupSummary(void *, L *);
extern u32 MenuWidget_GetLastResultEntryId(void);
extern s32 UnitList_CollectUnits(u32, u32, void *, u32);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
u32 UiWindow_SelectGroupedResultEntry(void *a)
{
    L l;
    u8 buf[0x18];
    s32 n;
    s32 i;
    n = MenuWidget_BuildEntryGroupSummary(a, &l);
    if (l.fl == 0) return 0xffff;
    {
        u32 k = MenuWidget_GetLastResultEntryId();
        i = 0;
        goto c1;
b1:
        if (k == *(u16 *)((u8 *)l.arr + (i << 1))) return k;
        i++;
c1:
        if (i < n) goto b1;
    }
    i = n - 1;
    goto c2;
b2:
    if (UnitList_CollectUnits(1, *(u16 *)((u8 *)l.arr + (i << 1)), buf, 6) > 0) return *(u16 *)((u8 *)l.arr + (i << 1));
    i--;
c2:
    if (i >= 0) goto b2;
    return 0xffff;
}
