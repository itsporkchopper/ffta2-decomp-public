#include "types.h"

extern u32 sSysState;
extern u32 data_ov013_0213e564;
extern u32 data_ov013_0213e560;
extern u8 data_ov013_0213e5e0[];
extern u8 data_ov013_0213e6a0[];
extern void func_ov013_02134c74(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_021372c4(void *f, void *a, u32 b, void *c, u32 d, s32 e);

s32 func_ov013_02134bd4(void)
{
    s32 r;
    if (sSysState != 4 && sSysState != 6 && sSysState != 5) goto go;
    return 1;
go:
    WH_ChangeSysState(4);
    r = func_ov013_021372c4(func_ov013_02134c74, data_ov013_0213e5e0, (u16)data_ov013_0213e560, data_ov013_0213e6a0, (u16)data_ov013_0213e564, 1);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}
