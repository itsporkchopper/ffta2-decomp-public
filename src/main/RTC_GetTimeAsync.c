#include "types.h"
typedef struct { u16 inited; u16 pad; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; } G0200;
extern G0200 data_02120a74;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern s32 RTCi_ReadRawTimeAsync(void);
u32 RTC_GetTimeAsync(u32 a, u32 b, u32 c) {
    u32 s = OS_DisableInterrupts();
    if (data_02120a74.f4 != 0) {
        OS_RestoreInterrupts(s);
        return 1;
    }
    data_02120a74.f4 = 1;
    OS_RestoreInterrupts(s);
    data_02120a74.f18 = 1;
    data_02120a74.f1c = 0;
    data_02120a74.fc = a;
    data_02120a74.f8 = b;
    data_02120a74.f14 = c;
    if (RTCi_ReadRawTimeAsync() != 0) return 0;
    return 3;
}
