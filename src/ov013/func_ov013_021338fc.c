#include "types.h"

typedef struct { volatile u16 f0; s16 f2; u16 f4; s16 f6; u8 p8[0xc]; s32 f14; } G;
typedef struct { volatile s32 f0; u8 p4[4]; u16 f8; u8 pa[2]; u8 fc; u8 pd[7]; } H;
typedef struct { u8 p[8]; u8 f8; } Q;
extern G gWirelessSession[];
extern H data_ov013_0213d170;
extern Q *data_ov013_0213d184;
extern s8 data_ov013_0213d18c;
extern s8 data_ov013_0213d18d;
extern s8 gWirelessResult;
extern s8 data_02129a6b;

extern u32 Rand_NextU32(s32 a);
extern Q *Wireless_GetParentSharedData(void);
extern void WirelessManager_Finalize(void);
extern void Wireless_SetPhase(s32 a);

s32 func_ov013_021338fc(s32 a, s32 b)
{
    switch (gWirelessSession[0].f2) {
    case 0:
        *(volatile s8 *)&data_ov013_0213d18c = 1;
        data_ov013_0213d170.f8 = 0;
        data_ov013_0213d170.fc = 0;
        data_ov013_0213d170.f0 = 1;
        gWirelessSession[0].f2++;
        gWirelessSession[0].f14 = a + Rand_NextU32(0) % 60;
        data_ov013_0213d184 = 0;
    case 1:
    {
        s32 t = gWirelessSession[0].f14;
        if (gWirelessSession[0].f6 < t) gWirelessSession[0].f6++;
        if (gWirelessSession[0].f6 < t) {
            Q *q = Wireless_GetParentSharedData();
            data_ov013_0213d184 = q;
            if (q == 0) break;
            data_ov013_0213d170.f8 = gWirelessSession[0].f0;
            data_ov013_0213d170.fc = 1;
            data_ov013_0213d170.f0 = 1;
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
            if (data_ov013_0213d184->f8 == 1) {
                data_ov013_0213d170.f8 = gWirelessSession[0].f0;
                data_ov013_0213d170.fc = 2;
                data_ov013_0213d170.f0 = 1;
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
            if (data_ov013_0213d184->f8 == 2) {
                data_ov013_0213d170.f8 = gWirelessSession[0].f0;
                data_ov013_0213d170.fc = 3;
                data_ov013_0213d170.f0 = 1;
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
            if (data_ov013_0213d184->f8 == 3) {
                data_ov013_0213d170.f8 = gWirelessSession[0].f0;
                data_ov013_0213d170.fc = 4;
                data_ov013_0213d170.f0 = 1;
                *(volatile s8 *)&data_ov013_0213d18d = 1;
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
            if (data_ov013_0213d184->f8 == 4) {
                *(volatile s8 *)&data_ov013_0213d18d = 1;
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
        data_ov013_0213d18d = 0;
        data_ov013_0213d18c = 0;
        data_02129a6b = 2;
        gWirelessResult = 5;
        return 0;
    case 0x400:
        WirelessManager_Finalize();
        Wireless_SetPhase(0);
        data_ov013_0213d18c = 0;
        return 0;
    }
    return 1;
}
