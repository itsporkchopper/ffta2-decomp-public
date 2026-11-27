#include "types.h"
extern struct { u32 f0; u8 pad[0x44]; u32 f48; } gNnsSoundCaptureThreadCreatedFlag;
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; s32 f28; s32 f2c; } G;
extern G gNnsSoundCaptureActive;
extern void MIi_CpuClear32(u32 a, u32 b, u32 c);
extern void DC_FlushRange(u32 a, u32 b);
extern void SND_StartTimer(u32 a, u32 b, u32 c, u32 d);
void NNSi_SndCaptureEndSleep(void)
{
    G *g = &gNnsSoundCaptureActive;
    if (gNnsSoundCaptureThreadCreatedFlag.f48 == 0) return;
    g->f1c = 0;
    MIi_CpuClear32(0, g->fc, g->f14);
    MIi_CpuClear32(0, g->f10, g->f14);
    DC_FlushRange(g->fc, g->f14);
    DC_FlushRange(g->f10, g->f14);
    SND_StartTimer(g->f24, g->f28, g->f2c >= 0 ? 1 << g->f2c : 0, 0);
}
