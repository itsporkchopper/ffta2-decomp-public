#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern s32 func_ov013_02136c5c(void *f);
extern void func_ov013_02135614(void);

s32 func_ov013_02135d7c(void)
{
    WH_ChangeSysState(3);
    if (func_ov013_02136c5c(func_ov013_02135614) == 2) return 1;
    WH_ChangeSysState(9);
    return 0;
}
