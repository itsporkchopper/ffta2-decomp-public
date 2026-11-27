#include "types.h"
#pragma opt_propagation off
#pragma opt_lifetimes off
typedef struct { u8 a, b, c; } R;
extern void *gMenuWidgetEntryStateOrderFilterMasks[];
extern s32 MenuWidget_MatchesEntryFilter(void *p, u16 id, s32 a, s32 b);
extern R *MenuWidget_GetSavedEntryRecord(u16 id);
void MenuWidget_DecrementSavedEntryStateOrders(u32 n)
{
    void *p; s32 i, z;
    i = 0; z = i; p = gMenuWidgetEntryStateOrderFilterMasks[n];
    goto cond;
body:
    if (MenuWidget_MatchesEntryFilter(p, i, z, z) != 0) {
        R *r = MenuWidget_GetSavedEntryRecord(i);
        if (r->c > 1) r->c--;
    }
    i++;
cond:
    if (i < 0x200) goto body;
}
