#include "types.h"
s32 func_020a5e30(void *k, void **a, u32 n)
{
    u8 i;
    i = 0;
    goto cond;
body:
    if (a[i] == k) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
