#include "types.h"

extern u32 gWirelessConnectMode;
extern u32 sSysState;
extern u8 gWhDataSharingInfo[];
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern void WirelessManager_Reset(void);
extern void WirelessManager_Finalize(void);
extern s32 func_ov013_02135440(void);
extern s32 WM_StartDataSharing(void *a, s32 b, s32 c, s32 d, s32 e);

#pragma opt_propagation off
void WH_StateOutStartChildMP(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    s32 r;
    if (v != 0) {
        if (v == 0xf || v == 0x9 || v == 0xd) return;
        WH_SetError(v);
        WirelessManager_Reset();
        return;
    }
    switch (*(u16 *)(a + 4)) {
    case 10:
        if (gWirelessConnectMode == 3) {
            if (sSysState == 6) return;
            if (sSysState == 4) {
                if (func_ov013_02135440() != 0) return;
                WirelessManager_Finalize();
                return;
            }
            goto def;
        } else if (gWirelessConnectMode == 5) {
            { s32 a3=3; r = WM_StartDataSharing(gWhDataSharingInfo, 0xd, a3, 0xc, 1);}
            if (r != 0) {
                WH_SetError(r);
                WirelessManager_Finalize();
                return;
            }
            WH_ChangeSysState(5);
            return;
        }
def:
        WH_ChangeSysState(4);
        break;
    case 11:
    case 12:
    case 13:
        break;
    }
}
