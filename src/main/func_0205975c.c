#include "types.h"
extern BOOL func_020596ac(void *a, s32 n);
s32 func_0205975c(void *a)
{
    s32 i = 5;
    goto cond;
body:
    if (func_020596ac(a, i) == 0) return i;
    i++;
cond:
    if (i <= 20) goto body;
    return 5;
}
