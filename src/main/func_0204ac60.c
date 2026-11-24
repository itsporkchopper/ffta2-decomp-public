#include "types.h"
#pragma opt_common_subs off
extern BOOL Text_IsControlCode(u8 c);
s32 func_0204ac60(u8 *d, u8 *s, u8 *t)
{
    s32 i;
    s32 j;
    u8 c;
    j = i = 0;
    goto cond1;
body1:
    if (Text_IsControlCode(c)) {
        d[i] = s[i];
        i++;
    }
    d[i] = s[i];
    i++;
cond1:
    if ((c = s[i]) != 0) goto body1;
    goto cond2;
body2:
    if (Text_IsControlCode(c)) {
        d[i] = t[j];
        j++;
        i++;
    }
    d[i] = t[j];
    j++;
    i++;
cond2:
    if ((c = t[j]) != 0) goto body2;
    d[i] = 0;
    return i + 1;
}
