#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);

void func_ov013_02134e5c(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        WH_SetError(v);
        return;
    }
    WH_ChangeSysState(1);
}
