#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    volatile u16 cnt;
    u16 h4;
    u16 idx;
    u8 *arr;
} S;
extern s32 func_ov007_021364f8(u32 a, u32 b, u32 c);

#pragma opt_strength_reduction off
void func_ov007_02136564(S *s, u32 mode, u32 key)
{
    s32 z;
    u8 *b;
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
    b = a + 1;
    goto ocond;
obody:
    j = z;
    goto icond;
ibody:
    if (func_ov007_021364f8(a[j], s->b0, mode) > func_ov007_021364f8(b[j], s->b0, mode)) {
        u8 t = a[j];
        a[j] = b[j];
        b[j] = t;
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
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
