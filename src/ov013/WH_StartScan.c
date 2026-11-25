#include "types.h"

typedef struct { u32 f0; u16 f4; u16 f6; u16 f8; u16 fa; u16 fc; } S;
extern u32 gWhScanCallback;
extern u16 gWhRequestedScanChannel;
extern S gWhScanParam;
extern u16 gWhAutoConnectFlag;
extern void WH_ChangeSysState(s32 a);
extern s32 WH_StateInStartScan(void);

s32 WH_StartScan(u32 a, u16 *b, u16 c)
{
    WH_ChangeSysState(2);
    gWhScanCallback = a;
    gWhRequestedScanChannel = c;
    gWhScanParam.f4 = 0;
    gWhAutoConnectFlag = 0;
    gWhScanParam.fc = b[2];
    gWhScanParam.fa = b[1];
    gWhScanParam.f8 = b[0];
    if (WH_StateInStartScan() != 0) return 1;
    WH_ChangeSysState(9);
    return 0;
}
