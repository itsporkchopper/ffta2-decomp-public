#include "types.h"

/* Measurement state, 0x0213e568..0x0213e574. MWCC lays BSS out in reverse
   definition order, so the highest object is defined first. */
u32 gWirelessRngState;
u16 gWirelessSelectedChannel;
u16 gWirelessBestChannelMeasurement;
u16 gWirelessBestChannelMask;

extern void OS_GetMacAddress(u16 *p);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern u32 WM_GetAllowedChannel(void);
extern u32 WM_MeasureChannel(void *callbackAddress, s32 b, s32 c, u32 d, s32 e);

u16 WH_StateInMeasureChannel(u16 channel);
void WH_StateOutMeasureChannel(u8 *callbackResult);
u32 WH_RequestChannelMeasurement(void *callbackAddress, u32 channel);
s16 WirelessManager_SelectChannelFromMask(u16 channelMask);

#pragma opt_propagation off
s32 WH_StartMeasureChannel(void)
{
    u16 macAddress[3];
    s32 result;
    u16 a;
    u16 b;
    u16 c;
    u32 g;
    OS_GetMacAddress(macAddress);
    c = macAddress[2];
    g = *(u32 *)0x027ffc3c;
    a = macAddress[0];
    b = macAddress[1];
    gWirelessRngState = (a + g + b + c) * 0x10dcd + 0x3039;
    gWirelessSelectedChannel = 0;
    gWirelessBestChannelMeasurement = 0x65;
    WH_ChangeSysState(3);
    result = WH_StateInMeasureChannel(1);
    if (result == 0x18) {
        WH_SetError(0x18);
        WH_ChangeSysState(9);
        return 0;
    }
    if (result == 2) return 1;
    WH_SetError(result);
    WH_ChangeSysState(9);
    return 0;
}
#pragma opt_propagation reset

u16 WH_StateInMeasureChannel(u16 channel)
{
    u32 allowedChannelMask = WM_GetAllowedChannel();
    if (allowedChannelMask == 0x8000) {
        WH_SetError(3);
        WH_ChangeSysState(9);
        return 3;
    }
    if (allowedChannelMask == 0) {
        WH_SetError(0x16);
        WH_ChangeSysState(9);
        return 0x18;
    }
    goto cond;
body:
    channel = channel + 1;
    if (channel > 0x10) return 0x18;
cond:
    if (!(allowedChannelMask & (1 << (channel - 1)))) goto body;
    return WH_RequestChannelMeasurement(WH_StateOutMeasureChannel, channel);
}

void WH_StateOutMeasureChannel(u8 *callbackResult)
{
    u16 result;
    u16 measurement;
    u16 y;
    u16 channel;
    if (*(u16 *)(callbackResult + 2) != 0) {
        WH_SetError(*(u16 *)(callbackResult + 2));
        WH_ChangeSysState(9);
        return;
    }
    measurement = *(u16 *)(callbackResult + 0xa);
    channel = *(u16 *)(callbackResult + 8);
    if (gWirelessBestChannelMeasurement > measurement) {
        gWirelessBestChannelMeasurement = measurement;
        gWirelessBestChannelMask = 1 << (channel - 1);
    } else if (gWirelessBestChannelMeasurement == measurement) {
        gWirelessBestChannelMask |= 1 << (channel - 1);
    }
    result = WH_StateInMeasureChannel(channel + 1);
    if (result == 0x18) {
        WH_ChangeSysState(7);
        return;
    }
    if (result == 2) return;
    WH_ChangeSysState(9);
}

u32 WH_RequestChannelMeasurement(void *callbackAddress, u32 channel)
{
    return WM_MeasureChannel(callbackAddress, 3, 0x11, channel, 0x1e);
}

u16 WH_GetMeasureChannel(void)
{
    WH_ChangeSysState(1);
    gWirelessSelectedChannel = WirelessManager_SelectChannelFromMask(gWirelessBestChannelMask);
    return gWirelessSelectedChannel;
}

#pragma opt_lifetimes off
s16 WirelessManager_SelectChannelFromMask(u16 channelMask)
{
    s16 i;
    u16 candidateCount;
    u32 candidateIndex;
    s16 lastChannel;
    u32 nextRngState;
    i = candidateCount = lastChannel = 0;
    goto c1;
b1:
    if (channelMask & (1 << i)) {
        lastChannel = i + 1;
        candidateCount++;
    }
    i++;
c1:
    if (i < 16) goto b1;
    if (candidateCount <= 1) return lastChannel;
    nextRngState = gWirelessRngState * 0x10dcd + 0x3039;
    candidateIndex = ((candidateCount * (nextRngState & 0xff)) << 8) >> 16;
    gWirelessRngState = nextRngState;
    i = 0;
    goto c2;
b2:
    if (channelMask & 1) {
        if (candidateIndex == 0) return i + 1;
        candidateIndex = (u16)(candidateIndex - 1);
    }
    channelMask >>= 1;
    i++;
c2:
    if (i < 16) goto b2;
    return 0;
}
#pragma opt_lifetimes reset
