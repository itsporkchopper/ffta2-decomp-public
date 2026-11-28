#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 a);
extern u8 gNnsArchiveStreamReleasedCommandListBase[];
extern void NNS_FndAppendListObject(void *a, void *b);

void NnsArcStream_ReleaseCommand(void *p)
{
    u32 r = OS_DisableInterrupts();
    NNS_FndAppendListObject(gNnsArchiveStreamReleasedCommandListBase, p);
    OS_RestoreInterrupts(r);
}
