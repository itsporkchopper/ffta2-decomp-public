#include "types.h"

extern void WH_ChangeSysState(s32 a);

void func_ov013_02135614(u8 *a)
{
    if (*(u16 *)(a + 2) != 0) {
        WH_ChangeSysState(10);
        return;
    }
    WH_ChangeSysState(0);
}
