#include "types.h"
extern BOOL func_0204a954(u32 v);
extern BOOL func_0204a968(u32 v, s32 w);

#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
s32 func_0204acf4(u8 *d, u8 *s, u8 *t)
{
    s32 i;
    s32 j;
    u32 c;
    u32 e;
    j = i = 0;
    goto cond1;
body1:
    if (func_0204a954(e)) {
        d[i] = s[i];
        i++;
    }
    d[i] = s[i];
    i++;
    c = d[i - 2];
    if (func_0204a968(c, 0)) goto next;
    if (func_0204a968(c, 1)) goto next;
cond1:
    e = s[i];
    if (e != 0) goto body1;
next:
    goto cond2;
body2:
    if (func_0204a954(e)) {
        d[i] = t[j];
        j++;
        i++;
    }
    d[i] = t[j];
    j++;
    i++;
    c = d[i - 2];
    if (func_0204a968(c, 0)) goto end;
    if (func_0204a968(c, 1)) goto end;
cond2:
    e = t[j];
    if (e != 0) goto body2;
end:
    d[i] = 0;
    return i + 1;
}
