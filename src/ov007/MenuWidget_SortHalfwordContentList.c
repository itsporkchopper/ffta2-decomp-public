#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    volatile u16 cnt;
    u16 h4;
    u16 idx;
    u16 *arr;
} S;
extern s32 MenuWidget_GetHalfwordContentSortKey(u32 a, u32 b, u32 c);

#pragma opt_strength_reduction off
void MenuWidget_SortHalfwordContentList(S *s, u32 mode, u32 key)
{
    s32 x;
    s32 n;
    s32 j;
    u16 *a;
    s32 z;
    if (s == 0) {
        return;
    }
    if (mode >= 7) {
        return;
    }
    if (mode == 0) {
        return;
    }
    a = s->arr;
    z = 0;
    n = s->cnt - 1;
    goto ocond;
obody:
    j = z;
    goto icond;
ibody:
    x = MenuWidget_GetHalfwordContentSortKey(a[j], s->b0, mode);
    if (x > MenuWidget_GetHalfwordContentSortKey(a[j + 1], s->b0, mode)) {
        u16 t = a[j];
        a[j] = a[j + 1];
        a[j + 1] = t;
    }
    j++;
icond:
    if (j < n) goto ibody;
    n--;
ocond:
    if (n >= 0) goto obody;
    n = 0;
    s->idx = n;
    if (key == 0xffff) {
        return;
    }
    goto fcond;
fbody:
    if (key == a[n]) {
        s->idx = n;
        return;
    }
    n++;
fcond:
    if (n < s->cnt) goto fbody;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
