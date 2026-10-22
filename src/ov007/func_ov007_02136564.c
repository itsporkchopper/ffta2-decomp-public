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
    u8 *a;
    u8 *b;
    s32 x;
    s32 n;
    s32 j;
    s32 z;
    s32 i;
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
    x = func_ov007_021364f8(a[j], s->b0, mode);
    if (x > func_ov007_021364f8(b[j], s->b0, mode)) {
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
    i = 0;
    s->idx = i;
    if (key == 0xffff) {
        return;
    }
    goto fcond;
fbody:
    if ((u8)key == a[i]) {
        s->idx = (u8)i;
        return;
    }
    i++;
fcond:
    if (i < s->cnt) goto fbody;
}
#pragma opt_strength_reduction reset
