#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 a);
extern u32 NNS_SndArcSetCurrent(u32 a);
extern u32 NNS_SndArcGetFileAddress(u32 a);
extern void NNS_SndArcSetFileAddress(u32 a, u32 b);

#pragma opt_lifetimes off
void NnsSndArc_ClearDisposedFileAddress(u32 a, u32 b, u32 c)
{
    u32 r4;
    u32 r5;
    if (b == 0) {
        return;
    }
    r5 = OS_DisableInterrupts();
    r4 = NNS_SndArcSetCurrent(b);
    if (a == NNS_SndArcGetFileAddress(c)) {
        NNS_SndArcSetFileAddress(c, 0);
    }
    NNS_SndArcSetCurrent(r4);
    OS_RestoreInterrupts(r5);
}
