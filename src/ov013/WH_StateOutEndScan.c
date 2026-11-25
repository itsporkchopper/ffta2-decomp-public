#include "types.h"

extern u16 gWhAutoConnectFlag;
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WH_StateInStartChild(void);

void WH_StateOutEndScan(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        WH_SetError(v);
        return;
    }
    WH_ChangeSysState(1);
    if (gWhAutoConnectFlag == 0) return;
    if (WH_StateInStartChild() != 0) return;
    WH_ChangeSysState(9);
}
