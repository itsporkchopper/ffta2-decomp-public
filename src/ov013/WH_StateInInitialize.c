#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02136bc8(void *a, void *f, s32 c);
extern void func_ov013_02135aa4(void);
extern u8 data_ov013_0213e6c0[];

s32 func_ov013_02135a60(void)
{
    s32 r;
    WH_ChangeSysState(3);
    r = func_ov013_02136bc8(data_ov013_0213e6c0, func_ov013_02135aa4, 1);
    if (r == 2) return 1;
    WH_SetError(r);
    WH_ChangeSysState(10);
    return 0;
}
