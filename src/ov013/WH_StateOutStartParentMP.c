#include "types.h"

extern u32 gWirelessConnectMode;
extern u32 sSysState;
extern u8 gWhDataSharingInfo[];
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WH_StateInStartParentKeyShare(void);
extern s32 WM_StartDataSharing(void *a, s32 b, s32 c, s32 d, s32 e);

#pragma opt_propagation off
void WH_StateOutStartParentMP(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    s32 r;
    if (v != 0) {
        WH_SetError(v);
        WH_ChangeSysState(9);
        return;
    }
    switch (*(u16 *)(a + 4)) {
    case 10:
        if (gWirelessConnectMode == 2) {
            if (sSysState == 4) {
                if (WH_StateInStartParentKeyShare() != 0) return;
                WH_ChangeSysState(9);
                return;
            }
            if (sSysState != 6) goto def;
            goto fin;
        } else if (gWirelessConnectMode == 4) {
            { s32 a=3; r = WM_StartDataSharing(gWhDataSharingInfo, 0xd, a, 0xc, 1);}
            if (r != 0) {
                WH_SetError(r);
                WH_ChangeSysState(9);
                return;
            }
            WH_ChangeSysState(5);
            return;
        }
def:
        WH_ChangeSysState(4);
        break;
fin:
        break;
    case 11:
    case 12:
    case 13:
        break;
    }
}
