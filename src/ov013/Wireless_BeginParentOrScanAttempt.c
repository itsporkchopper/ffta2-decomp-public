#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u16 f4; s16 f6; u8 p8[2]; u16 fa; u8 pc[4]; u32 f10; u32 f14; u16 f18; u16 f1a; u32 f1c; } G;
extern G gWirelessSession;
extern u8 gWirelessFoundParents[];
extern s32 gWirelessFoundParentCount;
extern s32 gWirelessSelectedParentIndex;
extern u8 gWirelessBroadcastBssid[];

extern void WH_StartMeasureChannel(void);
extern void Wireless_UpdateGameInfo(s32 a);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void WH_ParentConnect(s32 a, s32 b, s32 c);
extern u32 Rand_NextU32(s32 a);
extern void Wireless_SetPhase(s32 a);
extern void WH_StartScan(void *f, void *d, u32 mode);
extern void Wireless_OnParentFound(void);

#pragma opt_propagation off
void Wireless_BeginParentOrScanAttempt(s32 mode)
{
    switch (mode) {
    case 0:
    {
        if (gWirelessSession.f4 == 0) {
            WH_StartMeasureChannel();
        } else {
            gWirelessSession.fa++;
            Wireless_UpdateGameInfo(1);
            MI_CpuFill8(gWirelessFoundParents, 0, 0xf00);
            WH_ParentConnect(4, gWirelessSession.fa, gWirelessSession.f4);
        }
        gWirelessSession.f14 = Rand_NextU32(0) % 30 + 0xf0;
        Wireless_SetPhase(1);
    }
        break;
    case 1:
    {
        s32 z = 0;
        s32 m = z - 1;
        s32 *p = &gWirelessFoundParentCount;
        s32 *q = &gWirelessSelectedParentIndex;
        *p = z; *q = m;
        WH_StartScan(Wireless_OnParentFound, gWirelessBroadcastBssid, z);
        gWirelessSession.f14 = Rand_NextU32(0) % 30 + 0xb4;
        Wireless_SetPhase(3);
    }
        break;
    }
}
