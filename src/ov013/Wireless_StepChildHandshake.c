#include "types.h"

typedef struct { volatile u16 f0; s16 f2; u16 f4; s16 f6; u8 p8[0xc]; s32 f14; } G;
typedef struct { volatile s32 f0; u8 p4[4]; u16 f8; u8 pa[2]; u8 fc; u8 pd[7]; } H;
typedef struct { u8 p[8]; u8 f8; } Q;
extern G gWirelessSession[];
extern H gWirelessHandshakeSendUpdatePending;
extern Q *gWirelessHandshakeParentData;
extern s8 gWirelessHandshakeStarted;
extern s8 gWirelessHandshakeCancelPollDisabled;
extern s8 gWirelessResult;
extern s8 gWirelessSessionStartOrExitSelectionStorage;

extern u32 Rand_NextU32(s32 a);
extern Q *Wireless_GetParentSharedData(void);
extern void WirelessManager_Finalize(void);
extern void Wireless_SetPhase(s32 a);

s32 Wireless_StepChildHandshake(s32 a, s32 b)
{
    switch (gWirelessSession[0].f2) {
    case 0:
        *(volatile s8 *)&gWirelessHandshakeStarted = 1;
        gWirelessHandshakeSendUpdatePending.f8 = 0;
        gWirelessHandshakeSendUpdatePending.fc = 0;
        gWirelessHandshakeSendUpdatePending.f0 = 1;
        gWirelessSession[0].f2++;
        gWirelessSession[0].f14 = a + Rand_NextU32(0) % 60;
        gWirelessHandshakeParentData = 0;
    case 1:
    {
        s32 t = gWirelessSession[0].f14;
        if (gWirelessSession[0].f6 < t) gWirelessSession[0].f6++;
        if (gWirelessSession[0].f6 < t) {
            Q *q = Wireless_GetParentSharedData();
            gWirelessHandshakeParentData = q;
            if (q == 0) break;
            gWirelessHandshakeSendUpdatePending.f8 = gWirelessSession[0].f0;
            gWirelessHandshakeSendUpdatePending.fc = 1;
            gWirelessHandshakeSendUpdatePending.f0 = 1;
            gWirelessSession[0].f2 = ((volatile G *)gWirelessSession)->f2 + 1;
            gWirelessSession[0].f6 = 0;
        } else {
            gWirelessSession[0].f2 = 0x400;
        }
        break;
    }
    case 2:
        if (gWirelessSession[0].f6 < b) gWirelessSession[0].f6++;
        if (gWirelessSession[0].f6 < b) {
            if (gWirelessHandshakeParentData->f8 == 1) {
                gWirelessHandshakeSendUpdatePending.f8 = gWirelessSession[0].f0;
                gWirelessHandshakeSendUpdatePending.fc = 2;
                gWirelessHandshakeSendUpdatePending.f0 = 1;
                gWirelessSession[0].f2 = ((volatile G *)gWirelessSession)->f2 + 1;
                gWirelessSession[0].f6 = 0;
            }
        } else {
            gWirelessSession[0].f2 = 0x800;
        }
        break;
    case 3:
        if (gWirelessSession[0].f6 < b) gWirelessSession[0].f6++;
        if (gWirelessSession[0].f6 < b) {
            if (gWirelessHandshakeParentData->f8 == 2) {
                gWirelessHandshakeSendUpdatePending.f8 = gWirelessSession[0].f0;
                gWirelessHandshakeSendUpdatePending.fc = 3;
                gWirelessHandshakeSendUpdatePending.f0 = 1;
                gWirelessSession[0].f2 = ((volatile G *)gWirelessSession)->f2 + 1;
                gWirelessSession[0].f6 = 0;
            }
        } else {
            gWirelessSession[0].f2 = 0x800;
        }
        break;
    case 4:
        if (gWirelessSession[0].f6 < b) gWirelessSession[0].f6++;
        if (gWirelessSession[0].f6 < b) {
            if (gWirelessHandshakeParentData->f8 == 3) {
                gWirelessHandshakeSendUpdatePending.f8 = gWirelessSession[0].f0;
                gWirelessHandshakeSendUpdatePending.fc = 4;
                gWirelessHandshakeSendUpdatePending.f0 = 1;
                *(volatile s8 *)&gWirelessHandshakeCancelPollDisabled = 1;
                gWirelessSession[0].f2 = ((volatile G *)gWirelessSession)->f2 + 1;
                gWirelessSession[0].f6 = 0;
            }
        } else {
            gWirelessSession[0].f2 = 0x800;
        }
        break;
    case 5:
    {
        if (gWirelessSession[0].f6 < b) gWirelessSession[0].f6++;
        if (gWirelessSession[0].f6 < b) {
            if (gWirelessHandshakeParentData->f8 == 4) {
                *(volatile s8 *)&gWirelessHandshakeCancelPollDisabled = 1;
                gWirelessSession[0].f2 = ((volatile G *)gWirelessSession)->f2 + 1;
                gWirelessSession[0].f6 = 0;
                gWirelessResult = 1;
            }
        } else {
            gWirelessSession[0].f2 = 0x800;
        }
        break;
    }
    case 0x800:
        WirelessManager_Finalize();
        gWirelessHandshakeCancelPollDisabled = 0;
        gWirelessHandshakeStarted = 0;
        gWirelessSessionStartOrExitSelectionStorage = 2;
        gWirelessResult = 5;
        return 0;
    case 0x400:
        WirelessManager_Finalize();
        Wireless_SetPhase(0);
        gWirelessHandshakeStarted = 0;
        return 0;
    }
    return 1;
}
