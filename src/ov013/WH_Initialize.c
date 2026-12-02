#include "wireless_wh_parent_param.h"
#pragma opt_propagation off

u32 gWirelessConnectMode;
u16 gWhMyAid;
u16 gWhConnectBitmap;
s32 sErrCode;

extern s32 WH_StateInInitialize(void);
extern u32 gWhRecvBufferSize;
extern u32 gWhSendBufferSize;

s32 WH_Initialize(void)
{
    gWhRecvBufferSize = 0;
    gWhSendBufferSize = 0;
    gWhMyAid = 0;
    gWhConnectBitmap = 1;
    sErrCode = 0;
    gWhParentParam.gameInfoAddress = 0;
    gWhParentParam.gameInfoLength = 0;
    { s32 fl; fl = WH_StateInInitialize() == 0 ? 0 : (fl = 0, 1); return fl; }
}
