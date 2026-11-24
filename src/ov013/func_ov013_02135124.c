#include "types.h"

extern void func_ov013_0213514c(void);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02136f60(void *f);

s32 func_ov013_02135124(void)
{
    s32 r = func_ov013_02136f60(func_ov013_0213514c);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}
