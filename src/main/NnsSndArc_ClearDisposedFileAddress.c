#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 a);
extern u32 NNS_SndArcSetCurrent(u32 a);
extern u32 NNS_SndArcGetFileAddress(u32 idx);
extern void NNS_SndArcSetFileAddress(u32 idx, u32 fileAddress);

#pragma opt_lifetimes off
void NnsSndArc_ClearDisposedFileAddress(u32 mem, u32 ownerArchive, u32 fileId)
{
    u32 previousArchive;
    u32 irqState;
    if (ownerArchive == 0) {
        return;
    }
    irqState = OS_DisableInterrupts();
    previousArchive = NNS_SndArcSetCurrent(ownerArchive);
    if (mem == NNS_SndArcGetFileAddress(fileId)) {
        NNS_SndArcSetFileAddress(fileId, 0);
    }
    NNS_SndArcSetCurrent(previousArchive);
    OS_RestoreInterrupts(irqState);
}
