#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern void WirelessManager_Finalize(void);
extern s32 func_ov013_02135554(void);

void func_ov013_02135520(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        WH_SetError(v);
        WirelessManager_Finalize();
        return;
    }
    if (func_ov013_02135554() != 0) return;
    WH_ChangeSysState(9);
}
