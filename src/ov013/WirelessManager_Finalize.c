#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WirelessManager_Reset(void);
extern s32 func_ov013_02135498(void);
extern s32 WH_StateInEndChildMP(void);
extern s32 WH_StateInEndParentKeyShare(void);
extern s32 WH_StateInEndParentMP(void);
extern u32 sSysState;
extern u32 gWirelessConnectMode;

void WirelessManager_Finalize(void)
{
    u32 v = sSysState;
    if (v == 1) return;
    if (v != 6 && v != 5 && v != 4) {
    WH_ChangeSysState(3);
    WirelessManager_Reset();
    return;}
        WH_ChangeSysState(3);
        switch (gWirelessConnectMode) {
        case 3:
            if (func_ov013_02135498() != 0) return;
            WirelessManager_Reset();
            return;
        case 1:
        case 5:
            if (WH_StateInEndChildMP() != 0) return;
            WirelessManager_Reset();
            return;
        case 2:
            if (WH_StateInEndParentKeyShare() != 0) return;
            WirelessManager_Reset();
            return;
        case 0:
        case 4:
            if (WH_StateInEndParentMP() != 0) return;
            WirelessManager_Reset();
            return;
        }
        return;
}
