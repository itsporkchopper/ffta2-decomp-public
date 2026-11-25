#include "types.h"

typedef struct { u32 f0; u16 f4; u16 f6; } S;
extern u16 gWhRequestedScanChannel;
extern volatile S gWhScanParam;
extern u8 gWhBssDesc[];
extern void WH_StateOutStartScan(void);
extern void WH_SetError(s32 a);
extern u32 WM_GetAllowedChannel(void);
extern u16 WM_GetDispersionScanPeriod(void);
extern s32 WM_StartScan(void *f);

s32 WH_StateInStartScan(void)
{
    u32 r = WM_GetAllowedChannel();
    s32 q;
    if (r == 0x8000) {
        WH_SetError(3);
        return 0;
    }
    if (r == 0) {
        WH_SetError(0x16);
        return 0;
    }
    if (gWhRequestedScanChannel == 0) {
        while (1) {
            gWhScanParam.f4++;
            if (gWhScanParam.f4 > 0x10) gWhScanParam.f4 = 1;
            if (r & (1 << (gWhScanParam.f4 - 1))) { goto dn; }
            else { r = r; }
        }
        dn: ;
    } else {
        gWhScanParam.f4 = gWhRequestedScanChannel;
    }
    gWhScanParam.f6 = WM_GetDispersionScanPeriod();
    gWhScanParam.f0 = (u32)gWhBssDesc;
    q = WM_StartScan(WH_StateOutStartScan);
    if (q == 2) return 1;
    WH_SetError(q);
    return 0;
}
