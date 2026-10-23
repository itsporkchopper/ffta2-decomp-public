#include "types.h"

extern s32 func_02020000(s32 p);
extern void func_0201ffe8(s32 p);

s32 func_020ee278(s32 *a, s32 n)
{
    s32 i = 0;
    s32 r = 1;
    goto cond;
body:
    if (a[i] != 0) {
        if (func_02020000(a[i]) == 0) {
            r = 0;
        } else {
            func_0201ffe8(a[i]);
            a[i] = 0;
        }
    }
    i++;
cond:
    if (i < n) goto body;
    return r;
}
