#include "types.h"
extern struct { s32 f0; s32 f4; s32 f8; s32 fc; } data_0212f31c;
extern s32 data_0212f320[];
s32 func_020a4b74(s32 a)
{
    s32 base; s32 n; s32 *t; s32 i;
    if (a > 0x2400) return -1;
    base = data_0212f31c.f0;
    if (base != -1) {
        i = 0;
        n = data_0212f31c.fc;
        t = data_0212f320;
        goto cond;
body:
        if (t[i] == -1) {
            t[i] = base + i * 9 * 0x400;
            return t[i];
        }
        i++;
cond:
        if (i < n) goto body;
    }
    return -1;
}
