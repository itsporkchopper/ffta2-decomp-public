#include "types.h"

typedef struct { u8 p0[6]; s16 f6; } G;
extern G gWirelessSession;
extern s32 gWirelessConnectionPhaseBlocked;
extern s32 gWirelessSelectedParentIndex;
extern u8 gWirelessFoundParents[];

extern s32 WH_GetSystemState(void);
extern void WH_EndScan(void);
extern void WirelessManager_Finalize(void);
extern void Wireless_SetPhase(s32 a);
extern void WH_ChildConnect(s32 a, void *b);

#pragma opt_propagation off
s32 Wireless_PollScanAndConnect(s32 a)
{
    if (gWirelessSession.f6 < a) {
        s32 t = gWirelessConnectionPhaseBlocked;
        gWirelessSession.f6++;
        if (t != 0) return 0;
    }
    if (gWirelessConnectionPhaseBlocked != 0) {
        if (WH_GetSystemState() == 2) WH_EndScan();
fin:
        WirelessManager_Finalize();
        Wireless_SetPhase(0);
        return 0;
    }
    if (WH_GetSystemState() == 2) {
        WH_EndScan();
        return 1;
    }
    if (WH_GetSystemState() == 1) {
        s32 i = gWirelessSelectedParentIndex;
        if (i < 0) goto fin;
        WH_ChildConnect(5, gWirelessFoundParents + i * 0xc0);
        Wireless_SetPhase(2);
        return 1;
    }
    return 0;
}
