#pragma opt_propagation off
#include "types.h"

extern u32 sSysState;
extern u8 data_ov013_0213d220[];
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02138074(void *a);
extern s32 func_ov013_021354f0(void);

s32 func_ov013_02135498(void)
{
    s32 r;
    if (sSysState != 6) return 0;
    WH_ChangeSysState(3);
    r = func_ov013_02138074(data_ov013_0213d220);
    if (r != 0) {
        WH_SetError(r);
        return 0;
    }
    r = func_ov013_021354f0() == 0 ? 0 : (r = 0, 1);
    return r;
}
