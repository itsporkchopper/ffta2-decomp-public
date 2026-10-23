#include "types.h"
extern s32 func_0205d5d0(void);
extern u32 func_0205d618(s32 i);
extern s32 func_0205d5e0(s32 i);
s32 func_0205d58c(u32 v)
{
    s32 i = func_0205d5d0();
    goto cond;
body:
    if (v == func_0205d618(i)) return i;
    i = func_0205d5e0(i);
cond:
    if (i >= 0) goto body;
    return -1;
}
