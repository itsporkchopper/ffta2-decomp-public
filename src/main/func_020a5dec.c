#include "types.h"
extern s32 func_020a5da0(void *k);
extern void func_020a5cd0(void *k);
void func_020a5dec(void **a)
{
    u8 i;
    i = 0;
    goto cond;
body:
    if (a[i] != 0) {
        if (func_020a5da0(a[i]) == 0) func_020a5cd0(a[i]);
    }
    i++;
cond:
    if (i < 9) goto body;
}
