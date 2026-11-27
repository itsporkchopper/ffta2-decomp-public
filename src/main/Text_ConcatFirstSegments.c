#include "types.h"
extern BOOL Text_IsControlCode(u32 v);
extern BOOL Text_ControlCodeEquals(u32 v, s32 w);

#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
s32 Text_ConcatFirstSegments(u8 *d, u8 *s, u8 *t)
{
    s32 i;
    s32 j;
    u32 c;
    u32 e;
    j = i = 0;
    goto cond1;
body1:
    if (Text_IsControlCode(e)) {
        d[i] = s[i];
        i++;
    }
    d[i] = s[i];
    i++;
    c = d[i - 2];
    if (Text_ControlCodeEquals(c, 0)) goto next;
    if (Text_ControlCodeEquals(c, 1)) goto next;
cond1:
    e = s[i];
    if (e != 0) goto body1;
next:
    goto cond2;
body2:
    if (Text_IsControlCode(e)) {
        d[i] = t[j];
        j++;
        i++;
    }
    d[i] = t[j];
    j++;
    i++;
    c = d[i - 2];
    if (Text_ControlCodeEquals(c, 0)) goto end;
    if (Text_ControlCodeEquals(c, 1)) goto end;
cond2:
    e = t[j];
    if (e != 0) goto body2;
end:
    d[i] = 0;
    return i + 1;
}
