#include "types.h"
typedef struct { u16 inited; u16 pad; u32 requestLock; u32 completionCallback; u32 primaryRequestBuffer; u32 secondaryRequestBufferAddress; u32 callbackArgument; u32 requestSequence; u32 requestStep; u32 interruptCallback; u32 commonResult; } G0200;
extern G0200 gRtcInitializedFlag;
extern u32 RTC_GetTimeAsync(u32, void *, u32);
extern void RtcGetResultCallback(void);
extern void RtcWaitBusy(void);
u32 RTC_GetTime(u32 timeOut) {
    u32 asyncStatus = RTC_GetTimeAsync(timeOut, RtcGetResultCallback, 0);
    gRtcInitializedFlag.commonResult = asyncStatus;
    if (asyncStatus == 0) RtcWaitBusy();
    return gRtcInitializedFlag.commonResult;
}
