#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 a);
typedef struct {
    void *head;
    void *tail;
    u16 count;
    u16 linkOffset;
} NnsSoundList;

typedef char NnsSoundListSize[(sizeof(NnsSoundList) == 0xc) ? 1 : -1];

NnsSoundList gNnsArchiveStreamReleasedCommandListBase;
extern void NNS_FndAppendListObject(void *list, void *obj);

void NnsArcStream_ReleaseCommand(void *command)
{
    u32 interruptState = OS_DisableInterrupts();
    NNS_FndAppendListObject(&gNnsArchiveStreamReleasedCommandListBase, command);
    OS_RestoreInterrupts(interruptState);
}
