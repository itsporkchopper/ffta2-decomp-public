#include "types.h"

extern u32 sSysState;
extern u8 data_ov013_0213e4a0[];
extern void func_ov013_021351fc(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02136fa0(void *f, void *d, s32 a, s32 b, s32 c);

s32 func_ov013_02135198(void)
{
    s32 r;
    if (sSysState != 4 && sSysState != 6 && sSysState != 5) goto go;
    return 1;
go:
    WH_ChangeSysState(3);
    r = func_ov013_02136fa0(func_ov013_021351fc, data_ov013_0213e4a0, 0, 1, 0);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}
