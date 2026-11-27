#include "types.h"
extern BOOL Text_IsControlCode(u32 v);
extern BOOL Text_ControlCodeEquals(u32 v, s32 w);
#pragma opt_common_subs off
s32 Text_ConcatenateControlTerminatedStrings(u8 *d, u8 *s, u8 *t)
{
    s32 i;
    s32 j;
    u32 c;
    j = i = 0;
    goto cond1;
body1:
    if (Text_IsControlCode(c)) {
        d[i] = s[i];
        i++;
    }
    d[i] = s[i];
    i++;
    if (Text_ControlCodeEquals(d[i - 2], 1)) goto next;
cond1:
    c = s[i];
    if (c != 0) goto body1;
next:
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
    if (Text_ControlCodeEquals(d[i - 2], 1)) goto end;
cond2:
    c = t[j];
    if (c != 0) goto body2;
end:
    d[i] = 0;
    return i + 1;
}
