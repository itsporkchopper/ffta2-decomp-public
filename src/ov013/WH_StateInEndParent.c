#include "types.h"

extern void func_ov013_02134e5c(void);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02136e34(void *f);

s32 func_ov013_02134e34(void)
{
    s32 r = func_ov013_02136e34(func_ov013_02134e5c);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}
