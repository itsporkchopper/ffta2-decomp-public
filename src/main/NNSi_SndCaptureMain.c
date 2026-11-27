#include "types.h"
extern struct { u32 f0; u8 pad[0x44]; u32 f48; } gNnsSoundCaptureThreadCreatedFlag;
typedef struct G { u32 f0; u32 f4; u8 pad[0x1c]; u32 f24; u32 f28; u8 pad2[0x10]; u8 f3c[0x10]; u32 f4c; u32 f50; } G;
extern G gNnsSoundCaptureActive;
extern void NNSi_SndFaderUpdate(void *p);
extern u32 NNSi_SndFaderIsFinished(void *p);
extern s32 NNSi_SndFaderGet(void *p);
extern void NNSi_SndCaptureStop(void);
extern void SND_SetChannelVolume(u32 a, u32 b, u32 c);
void NNSi_SndCaptureMain(void)
{
    s32 v;
    G *g = &gNnsSoundCaptureActive;
    if (gNnsSoundCaptureThreadCreatedFlag.f48 == 0) return;
    if (g->f4 != 0) return;
    NNSi_SndFaderUpdate(g->f3c);
    if (g->f4c != 0 && NNSi_SndFaderIsFinished(g->f3c) != 0) {
        NNSi_SndCaptureStop();
        return;
    }
    v = NNSi_SndFaderGet(g->f3c) >> 8;
    if (v == g->f50) return;
    SND_SetChannelVolume(g->f24, v, 0);
    g->f50 = v;
}
