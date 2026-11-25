#include "types.h"
extern BOOL Text_IsControlCode(u32 v);
s32 Text_CopyEncodedWithoutTerminator(u8 *d, u8 *s)
{
    s32 i = 0;
    goto cond;
body:
    if (Text_IsControlCode(s[i])) {
        d[i] = s[i];
        i++;
    }
    d[i] = s[i];
    i++;
cond:
    if (s[i] != 0) goto body;
    return i;
}
