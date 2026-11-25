#include "types.h"
#pragma opt_propagation off

typedef struct { u32 a; u16 b; u8 pad[0x5a]; } S;

extern s32 WH_StateInInitialize(void);
extern S gWhParentParam;
extern u32 gWhRecvBufferSize;
extern u32 gWhSendBufferSize;
extern u16 gWhMyAid;
extern u32 sErrCode;
extern u16 gWhConnectBitmap;

s32 WH_Initialize(void)
{
    gWhRecvBufferSize = 0;
    gWhSendBufferSize = 0;
    gWhMyAid = 0;
    gWhConnectBitmap = 1;
    sErrCode = 0;
    gWhParentParam.a = 0;
    gWhParentParam.b = 0;
    { s32 fl; fl = WH_StateInInitialize() == 0 ? 0 : (fl = 0, 1); return fl; }
}
