#include "types.h"
extern BOOL Text_IsControlCode(u32 v);
s32 Text_GetSizeWithTerminator(u8 *s)
{
    s32 i = 0;
    goto cond;
body:
    if (Text_IsControlCode(s[i])) i++;
    i++;
cond:
    if (s[i] != 0) goto body;
    return i + 1;
}
