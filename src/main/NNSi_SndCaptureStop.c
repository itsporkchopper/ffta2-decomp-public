#include "types.h"
extern struct { u32 f0; u8 pad[0x44]; u32 f48; } gNnsSoundCaptureThreadCreatedFlag;
typedef struct G { u32 f0; u32 f4; u8 pad[0x18]; u32 f20; u32 f24; s32 f28; s32 f2c; } G;
extern G gNnsSoundCaptureActive;
extern u8 gNnsSoundCaptureStopMessageQueueBase[];
extern void SND_StopTimer(u32 a, u32 b, u32 c, u32 d);
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32 a);
extern void SND_WaitForCommandProc(u32 a);
extern s32 OS_ReceiveMessage(void *p, u32 a, u32 b);
extern void NNS_SndUnlockCapture(s32 a);
extern void NNS_SndUnlockChannel(u32 a);
extern void NNS_SndFreeAlarm(s32 a);
extern void SND_SetOutputSelector(u32 a, u32 b, u32 c, u32 d);
void NNSi_SndCaptureStop(void)
{
    G *g = &gNnsSoundCaptureActive;
    BOOL f;
    u32 r;
    if (gNnsSoundCaptureThreadCreatedFlag.f48 == 0) return;
    f = g->f2c >= 0;
    SND_StopTimer(g->f24, g->f28, f ? 1 << g->f2c : 0, 0);
    if (f) {
        r = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(r);
        while (OS_ReceiveMessage(gNnsSoundCaptureStopMessageQueueBase, 0, 0) != 0) {
        }
    }
    if (g->f28 != 0) NNS_SndUnlockCapture(g->f28);
    if (g->f20 != 0) NNS_SndUnlockChannel(g->f20);
    if (f) NNS_SndFreeAlarm(g->f2c);
    if (g->f4 == 1) SND_SetOutputSelector(0, 0, 0, 0);
    g->f0 = 0;
}
