#include "types.h"

extern u8 data_ov013_0213e580[];
extern void func_ov013_02134a78(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02136c9c(void *f, void *d);

s32 func_ov013_02134a38(void)
{
    s32 r;
    WH_ChangeSysState(3);
    r = func_ov013_02136c9c(func_ov013_02134a78, data_ov013_0213e580);
    if (r == 2) return 1;
    WH_SetError(r);
    WH_ChangeSysState(9);
    return 0;
}
