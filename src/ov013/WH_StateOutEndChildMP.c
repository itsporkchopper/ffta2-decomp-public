#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern void WirelessManager_Finalize(void);
extern s32 WH_StateInEndChild(void);

void WH_StateOutEndChildMP(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        WH_SetError(v);
        WirelessManager_Finalize();
        return;
    }
    if (WH_StateInEndChild() != 0) return;
    WH_ChangeSysState(9);
}
