#include "types.h"

extern s32 MenuWidget_IsMessageIndexFlagEnabled(s32);

u32 MenuWidget_CollectFlagEnabledMessageIndices(u8 *buf, u32 max)
{
    s32 i;
    u32 n;
    u8 *b = buf;
    u32 m = max;
    n = 0;
    i = 0;
    goto cond;
body:
    if (MenuWidget_IsMessageIndexFlagEnabled(i) == 0) goto next;
    if (b != 0 && m != 0) b[n] = i;
    n = (n + 1) & 0xff;
    if (m == 0) goto next;
    if (n >= m) goto done;
next:
    i++;
cond:
    if (i < 0x41) goto body;
done:
    return n;
}
