#include "types.h"

extern s32 SaveData_GetFlag(u32);

u32 MenuWidget_CollectFlaggedMessageIndices(u8 *buf, u32 max)
{
    s32 i;
    u32 n;
    u8 *b = buf;
    u32 m = max;
    s32 zero;
    s32 one;
    s32 ok;
    n = 0;
    i = 0;
    zero = 0;
    one = 1;
    goto cond;
body:
    ok = SaveData_GetFlag((u16)(i + 0x654)) ? one : zero;
    if (ok == 0) goto next;
    if (b != 0 && m != 0) b[n] = i;
    n = (n + 1) & 0xff;
    if (m == 0) goto next;
    if (n >= m) goto done;
next:
    i++;
cond:
    if (i < 0x48) goto body;
done:
    return n;
}
