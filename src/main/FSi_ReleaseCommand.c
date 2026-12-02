#include "types.h"
typedef struct FsFileState FsFileState;
struct FsFileState { FsFileState *prev; FsFileState *next; u32 pad8; u32 flags; u32 command; u32 result; u8 waitQueue[1]; };
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
void FSi_ReleaseCommand(FsFileState *file, u32 result) {
    u32 irq = OS_DisableInterrupts();
    FsFileState *prev = file->prev;
    FsFileState *next = file->next;
    if (prev != 0) prev->next = next;
    if (next != 0) next->prev = prev;
    file->prev = 0;
    file->next = 0;
    file->flags &= ~0x4f;
    file->result = result;
    OS_WakeupThread(file->waitQueue);
    OS_RestoreInterrupts(irq);
}
