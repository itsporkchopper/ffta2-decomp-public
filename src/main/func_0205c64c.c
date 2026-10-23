#include "types.h"

extern u32 func_020b5424(void *, s32);

void *func_0205c64c(void **arr, s32 n, s32 a, s32 b, void *skip)
{
    u8 x;
    s32 i;
    void *s;
    u8 y;
    s = skip; i = 0;
    goto cond;
body:
    if (arr[i] != s) {
        x = func_020b5424(arr[i], 0x2e);
        y = func_020b5424(arr[i], 0x2f);
        if (a == x && b == y) {
            return arr[i];
        }
    }
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
