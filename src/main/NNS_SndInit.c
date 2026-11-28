#include "types.h"

typedef struct {
    s8 f0;
    u8 pad1[3];
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 pad18;
    u32 f1c;
    u32 f20;
} S;

extern S gNnsSoundInitState;
extern u8 gNnsSoundPreSleepCallback[];
extern u8 gNnsSoundPostSleepCallbackStorageBase[];
extern void SND_Init(void);
extern void PM_PrependPreSleepCallback(void *p);
extern void PM_AppendPostSleepCallback(void *p);
extern void NNSi_SndInitResourceMgr(void);
extern void NNSi_SndCaptureInit(void);
extern void NNSi_SndPlayerInit(void);
extern void NnsSound_BeginSleep(void);
extern void NnsSound_EndSleep(void);

void NNS_SndInit(void)
{
    if (gNnsSoundInitState.fc != 0) {
        return;
    }
    gNnsSoundInitState.fc = 1;
    SND_Init();
    gNnsSoundInitState.f10 = (u32)NnsSound_BeginSleep;
    gNnsSoundInitState.f14 = 0;
    gNnsSoundInitState.f1c = (u32)NnsSound_EndSleep;
    gNnsSoundInitState.f20 = 0;
    PM_PrependPreSleepCallback(gNnsSoundPreSleepCallback);
    PM_AppendPostSleepCallback(gNnsSoundPostSleepCallbackStorageBase);
    NNSi_SndInitResourceMgr();
    NNSi_SndCaptureInit();
    NNSi_SndPlayerInit();
    gNnsSoundInitState.f0 = -1;
    gNnsSoundInitState.f4 = 1;
}
