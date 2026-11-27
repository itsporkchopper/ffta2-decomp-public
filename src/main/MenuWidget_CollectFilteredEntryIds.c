#include "types.h"
#pragma opt_lifetimes off
extern void MenuWidget_CalculateEntryListingPriorityCutoff(u8 *a, u32 *b);
extern u32 MenuWidget_ClassifyEntryListingPriority(u16 id);
extern u32 MenuWidget_AppendEntryPassingAdditionalFilters(u16 id, u32 flags, u16 *list, u32 n);
extern s32 MenuWidget_MatchesEntryFilter(u32 flags, u16 id, s32 a, s32 b);
u32 MenuWidget_CollectFilteredEntryIds(u32 flags, u16 *list, u32 limit)
{
    u8 a;
    u32 b;
    u32 k;
    s32 i;
    u32 cnt, j, r, m10;
    cnt = 0;
    if (flags & 0x30) {
        MenuWidget_CalculateEntryListingPriorityCutoff(&a, &b);
        i = j = 0;
        k = flags & 0x20;
        m10 = flags & 0x10;
        goto c0;
b0:
        r = MenuWidget_ClassifyEntryListingPriority(i);
        if (r < a) {
            if (m10 != 0) cnt = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, list, cnt);
        } else if (r == a) {
            if (j < b) {
                if (m10 != 0) cnt = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, list, cnt);
            } else {
                if (k != 0) cnt = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, list, cnt);
            }
            j++;
        } else if (r < 6) {
            if (k != 0) cnt = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, list, cnt);
        } else if (r == 7) {
            if (k != 0) cnt = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, list, cnt);
        }
        if (limit != 0) {
            if (cnt == limit) return cnt;
        }
        i++;
c0:
        if (i < 0x200) goto b0;
    }
    i = k = j = 0;
    goto c1;
b1:
    if (MenuWidget_MatchesEntryFilter(flags, i, j, j) != 0) {
        u32 x = cnt;
        if (list != 0) {
            x = k;
            goto c2;
b2:
            if (i == list[x]) goto d2;
            x++;
c2:
            if (x < cnt) goto b2;
d2:;
        }
        if (x == cnt) cnt = MenuWidget_AppendEntryPassingAdditionalFilters(i, flags, list, cnt);
        if (limit != 0) {
            if (cnt == limit) return cnt;
        }
    }
    i++;
c1:
    if (i < 0x200) goto b1;
    return cnt;
}
