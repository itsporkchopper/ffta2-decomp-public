#include "types.h"
extern s32 RtcSendPxiCommand(u32);
s32 RTCi_WriteRawStatus2Async(void) {
    return RtcSendPxiCommand(0x27);
}
