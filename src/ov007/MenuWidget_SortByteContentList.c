#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct {
    u8 b0;
    u8 b1;
    volatile u16 cnt;
    u16 h4;
    u16 idx;
    u8 *arr;
} S;
extern s32 MenuWidget_GetByteContentSortKey(u32 a, u32 b, u32 c);

void MenuWidget_SortByteContentList(S *s, u32 mode, u16 key)
{
    s32 r;
    s32 z;
    s32 n;
    s32 j;
    u8 *a;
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
    r = MenuWidget_GetByteContentSortKey(a[j], s->b0, mode);
    if (r > MenuWidget_GetByteContentSortKey((a + 1)[j], s->b0, mode)) {
        u8 t = a[j];
        a[j] = (a + 1)[j];
        (a + 1)[j] = t;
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
    if ((u8)key == a[n]) {
        s->idx = (u8)n;
        return;
    }
    n++;
fcond:
    if (n < s->cnt) goto fbody;
}
