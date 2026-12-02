#include "types.h"
typedef struct { u16 inited; u16 pad; u32 requestLock; u32 completionCallback; u32 primaryRequestBuffer; u32 secondaryRequestBufferAddress; u32 callbackArgument; u32 requestSequence; u32 requestStep; u32 interruptCallback; u32 commonResult; } G0200;
extern G0200 gRtcInitializedFlag;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern s32 RTCi_ReadRawTimeAsync(void);
u32 RTC_GetTimeAsync(u32 timeOut, u32 completionCallback, u32 callbackArgument) {
    u32 savedInterrupts = OS_DisableInterrupts();
    if (gRtcInitializedFlag.requestLock != 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return 1;
    }
    gRtcInitializedFlag.requestLock = 1;
    OS_RestoreInterrupts(savedInterrupts);
    gRtcInitializedFlag.requestSequence = 1;
    gRtcInitializedFlag.requestStep = 0;
    gRtcInitializedFlag.primaryRequestBuffer = timeOut;
    gRtcInitializedFlag.completionCallback = completionCallback;
    gRtcInitializedFlag.callbackArgument = callbackArgument;
    if (RTCi_ReadRawTimeAsync() != 0) return 0;
    return 3;
}
