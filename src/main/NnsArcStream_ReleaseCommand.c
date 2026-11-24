#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 a);
extern u8 data_02124dbc[];
extern void NNS_FndAppendListObject(void *a, void *b);

void NnsArcStream_ReleaseCommand(void *p)
{
    u32 r = OS_DisableInterrupts();
    NNS_FndAppendListObject(data_02124dbc, p);
    OS_RestoreInterrupts(r);
}
