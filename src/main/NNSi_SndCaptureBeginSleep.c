#include "types.h"
extern struct { u32 f0; u8 pad[0x44]; u32 f48; } gNnsSoundCaptureThreadCreatedFlag;
typedef struct G { u32 f0; u32 f4; u8 pad[0x18]; u32 f20; u32 f24; s32 f28; s32 f2c; } G;
extern G gNnsSoundCaptureActive;
extern void SND_StopTimer(u32 a, u32 b, u32 c, u32 d);
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32 a);
extern void SND_WaitForCommandProc(u32 a);
void NNSi_SndCaptureBeginSleep(void)
{
    u32 r;
    G *g = &gNnsSoundCaptureActive;
    if (gNnsSoundCaptureThreadCreatedFlag.f48 == 0) return;
    SND_StopTimer(g->f24, g->f28, g->f2c >= 0 ? 1 << g->f2c : 0, 0);
    r = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(r);
}
