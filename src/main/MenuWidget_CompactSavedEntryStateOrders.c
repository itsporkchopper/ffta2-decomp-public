#include "types.h"
typedef struct { u8 b0; u8 b1; u8 b2; } E;
extern const u32 gMenuWidgetEntryStateOrderFilterMasks[];
extern s16 gMenuWidgetEntryStateOrderCache[];
extern s32 MenuWidget_MatchesEntryFilter(u32 mask, u16 id, s32 flag, void *src);
extern E *MenuWidget_GetSavedEntryRecord(u16 id);
void MenuWidget_CompactSavedEntryStateOrders(u32 idx)
{
    E *e;
    unsigned long mask = gMenuWidgetEntryStateOrderFilterMasks[idx];
    s32 z;
    s32 mn;
    s32 i;
    u8 v;
    u8 k = 1;
    u8 m;
    goto cond;
body:
        i = 0; z = i;
        mn = 0x100;
        goto c1;
    b1:
        if (MenuWidget_MatchesEntryFilter(mask, i, z, (void *)z) != 0) {
            v = MenuWidget_GetSavedEntryRecord(i)->b2 & 0xff;
            if (v >= k) { if (v < mn) mn = v; }
        }
        i++;
    c1:
        if (i < 0x200) goto b1;
        if (mn == 0x100) goto done;
        m = mn;
        if (m > k) {
            i = 0; z = i;
            goto c2;
        b2:
            if (MenuWidget_MatchesEntryFilter(mask, i, z, (void *)z) != 0) {
                e = MenuWidget_GetSavedEntryRecord(i);
                if (e->b2 == m) e->b2 = k;
            }
            i++;
        c2:
            if (i < 0x200) goto b2;
            gMenuWidgetEntryStateOrderCache[idx] = k;
        }
    k++;
cond:
    if (k < 0xff) goto body;
done:
    if (gMenuWidgetEntryStateOrderCache[idx] == -1) gMenuWidgetEntryStateOrderCache[idx] = k - 1;
}
