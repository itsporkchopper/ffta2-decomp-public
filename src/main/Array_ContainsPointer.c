#include "types.h"
s32 Array_ContainsPointer(void *k, void **a, u32 n)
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
