#include "types.h"
extern BOOL func_0204a954(u32 v);
s32 func_0204ab94(u8 *s)
{
    s32 i = 0;
    goto cond;
body:
    if (func_0204a954(s[i])) i++;
    i++;
cond:
    if (s[i] != 0) goto body;
    return i + 1;
}
