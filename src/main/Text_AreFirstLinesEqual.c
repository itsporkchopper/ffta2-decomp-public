#include "types.h"
extern u32 Text_GetLineLength(u8 *s);
BOOL Text_AreFirstLinesEqual(u8 *a, u8 *b)
{
    s32 n = Text_GetLineLength(a) & 0xff;
    s32 i;
    if (n != (Text_GetLineLength(b) & 0xff)) return 0;
    i = 0;
    goto cond;
body:
    if (a[i] != b[i]) return 0;
    i++;
cond:
    if (i < n + 1) goto body;
    return 1;
}
