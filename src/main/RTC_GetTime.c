#include "types.h"
typedef struct { u16 inited; u16 pad; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; } G0200;
extern G0200 gRtcInitializedFlag;
extern u32 RTC_GetTimeAsync(u32, void *, u32);
extern void RtcGetResultCallback(void);
extern void RtcWaitBusy(void);
u32 RTC_GetTime(u32 a) {
    u32 r = RTC_GetTimeAsync(a, RtcGetResultCallback, 0);
    gRtcInitializedFlag.f24 = r;
    if (r == 0) RtcWaitBusy();
    return gRtcInitializedFlag.f24;
}
