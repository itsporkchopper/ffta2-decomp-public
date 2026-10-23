#include "types.h"
extern struct { s32 f0; s32 f4; s32 f8; s32 fc; } data_0212f31c;
extern s32 data_0212f320[];
void func_020a4be0(s32 a)
{
    s32 n; s32 *t; s32 i;
    if (a == -1) return;
    i = 0;
    n = data_0212f31c.fc;
    t = data_0212f320;
    goto cond;
body:
    if (a == t[i]) {
        t[i] = -1;
        return;
    }
    i++;
cond:
    if (i < n) goto body;
}
