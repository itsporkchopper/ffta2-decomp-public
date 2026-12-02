#include "types.h"
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32 flags);
extern void SND_WaitForCommandProc(u32 n);
void NnsSoundHeap_SynchronizeDisposal(void)
{
    u32 r = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(r);
}
