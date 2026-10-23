#include "types.h"
extern u16 *func_020cb02c(void *a);
extern u16 *func_020cb190(s32 i);
s32 func_020bc620(void *a, u32 b) {
    u16 *t;
    s32 i;
    if (a == 0) return -1;
    if (b == 0) return -1;
    t = func_020cb02c(a);
    i = t[0];
    goto cond;
body:
    {
        u32 v = *func_020cb190(i);
        if (v == b) return i;
    }
    i++;
cond:
    if (i <= t[1]) goto body;
    return -2;
}
