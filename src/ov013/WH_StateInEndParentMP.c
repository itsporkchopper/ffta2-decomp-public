#include "types.h"

extern void func_ov013_02134e04(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02137468(void *f);

s32 func_ov013_02134dd4(void)
{
    s32 r;
    WH_ChangeSysState(3);
    r = func_ov013_02137468(func_ov013_02134e04);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}
