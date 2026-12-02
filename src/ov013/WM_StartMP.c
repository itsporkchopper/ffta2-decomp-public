#include "types.h"

typedef struct { u32 f0; u16 f4; u16 f6; u32 f8; u32 fc; } T;

extern void MIi_CpuClear32(s32 v, void *dst, u32 n);
extern s32 WMi_StartMP(s32 callbackAddress, u32 receiveBuffer, s32 receiveBufferSize, u32 sendBuffer, u16 sendBufferSize, void *source);

s32 WM_StartMP(s32 callbackAddress, u32 receiveBuffer, s32 receiveBufferSize, u32 sendBuffer, u16 sendBufferSize, u16 f)
{
    T mpParameters;

    MIi_CpuClear32(0, &mpParameters, 0x10);
    mpParameters.f0 = 3;
    mpParameters.f4 = f;
    mpParameters.f6 = f;
    return WMi_StartMP(callbackAddress, receiveBuffer, receiveBufferSize, sendBuffer, sendBufferSize, &mpParameters);
}
