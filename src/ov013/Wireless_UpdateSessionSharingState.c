#include "types.h"

typedef struct { u8 p0[0x10]; s32 f10; u8 p14[8]; s32 f1c; } G;
extern G gWirelessSession;
extern s32 gWirelessLastSysState;
extern s32 gWirelessPhaseSnapshot;
extern s32 gWirelessFoundParentCount;
extern s32 gWirelessConnectionPhaseBlocked;

extern s32 WH_GetSystemState(void);
extern void Wireless_StepDataSharing(void);

void Wireless_UpdateSessionSharingState(void)
{
    s32 r = WH_GetSystemState();
    gWirelessLastSysState = r;
    if (r == 3 || (r == 2 && gWirelessFoundParentCount == 0)) {
        gWirelessConnectionPhaseBlocked = 1;
    } else {
        gWirelessConnectionPhaseBlocked = 0;
    }
    Wireless_StepDataSharing();
    if (gWirelessPhaseSnapshot == gWirelessSession.f1c) {
        gWirelessSession.f10++;
    }
}
