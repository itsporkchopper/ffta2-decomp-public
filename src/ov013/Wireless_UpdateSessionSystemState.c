#include "types.h"
#pragma opt_propagation off

typedef struct { u8 p0[8]; u16 f8; u16 fa; u8 pc[0x10]; s32 f1c; } G;
extern G gWirelessSession;
extern s32 gWirelessLastSysState;
extern s32 gWirelessPhaseSnapshot;

extern s32 WH_GetSystemState(void);
extern void Wireless_SetPhase(s32 a);
extern s32 WH_GetMeasureChannel(void);
extern void WH_ParentConnect(s32 a, s32 b, s32 c);

void Wireless_UpdateSessionSystemState(void)
{
    s32 r = WH_GetSystemState();
    s32 t = gWirelessSession.f1c;
    gWirelessLastSysState = r;
    gWirelessPhaseSnapshot = t;
    if (r != 7) {
        if (r == 9) Wireless_SetPhase(4);
        return;
    }
    {
        s32 q = WH_GetMeasureChannel();
        gWirelessSession.fa++;
        WH_ParentConnect(4, gWirelessSession.fa, q);
    }
}
