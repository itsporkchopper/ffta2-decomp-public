#include "types.h"
extern u32 func_0204ab30(u8 *s);
BOOL func_0204aec4(u8 *a, u8 *b)
{
    s32 n = func_0204ab30(a) & 0xff;
    s32 i;
    if (n != (func_0204ab30(b) & 0xff)) return 0;
    i = 0;
    goto cond;
body:
    if (a[i] != b[i]) return 0;
    i++;
cond:
    if (i < n + 1) goto body;
    return 1;
}
