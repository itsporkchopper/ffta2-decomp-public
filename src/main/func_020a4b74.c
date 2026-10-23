#include "types.h"
extern struct { s32 f0; s32 f4; s32 f8; s32 fc; } data_0212f31c;
extern s32 data_0212f320[];
s32 func_020a4b74(s32 a)
{
    s32 base;
    s32 i;
    s32 n;
    if (a > 0x2400) return -1;
    base = data_0212f31c.f0;
    if (base != -1) {
        i = 0;
        n = data_0212f31c.fc;
        goto cond;
body:
        if (data_0212f320[i] == a) {
            data_0212f320[i] = base + i * 9 * 0x400;
            return base + i * 9 * 0x400;
        }
        i++;
cond:
        if (i < n) goto body;
    }
    return -1;
}
