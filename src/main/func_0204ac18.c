#include "types.h"
extern BOOL func_0204a954(u32 v);
s32 func_0204ac18(u8 *d, u8 *s)
{
    s32 i = 0;
    goto cond;
body:
    if (func_0204a954(s[i])) {
        d[i] = s[i];
        i++;
    }
    d[i] = s[i];
    i++;
cond:
    if (s[i] != 0) goto body;
    return i;
}
