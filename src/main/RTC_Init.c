#include "types.h"
typedef struct { u16 inited; u16 pad; u32 requestLock; u32 completionCallback; u32 primaryRequestBuffer; u32 secondaryRequestBufferAddress; u32 callbackArgument; u32 requestSequence; u32 requestStep; u32 interruptCallback; u32 commonResult; } G0200;
extern G0200 gRtcInitializedFlag;
extern void PXI_Init(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void RtcCommonCallback(void);
void RTC_Init(void) {
    
    if (gRtcInitializedFlag.inited != 0) return;
    gRtcInitializedFlag.inited = 1;
    gRtcInitializedFlag.requestLock = 0;
    gRtcInitializedFlag.completionCallback = 0;
    gRtcInitializedFlag.interruptCallback = 0;
    gRtcInitializedFlag.primaryRequestBuffer = 0;
    gRtcInitializedFlag.secondaryRequestBufferAddress = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(5, 1) == 0) {}
    PXI_SetFifoRecvCallback(5, RtcCommonCallback);
}
