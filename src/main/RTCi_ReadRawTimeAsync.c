#include "types.h"
extern s32 RtcSendPxiCommand(u32);
s32 RTCi_ReadRawTimeAsync(void) {
    return RtcSendPxiCommand(0x12);
}
