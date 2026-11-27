#include "types.h"
typedef struct { u16 inited; u16 pad; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; } G0200;
extern G0200 gRtcInitializedFlag;
extern void PXI_Init(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void RtcCommonCallback(void);
void RTC_Init(void) {
    
    if (gRtcInitializedFlag.inited != 0) return;
    gRtcInitializedFlag.inited = 1;
    gRtcInitializedFlag.f4 = 0;
    gRtcInitializedFlag.f8 = 0;
    gRtcInitializedFlag.f20 = 0;
    gRtcInitializedFlag.fc = 0;
    gRtcInitializedFlag.f10 = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(5, 1) == 0) {}
    PXI_SetFifoRecvCallback(5, RtcCommonCallback);
}
