#include "types.h"

typedef struct FsFileState {
    u8 pad0[0x14];
    u32 result;
} FsFileState;

typedef struct FsArchiveState {
    u8 pad0[0xc];
    u8 asyncEndQueue[0x10];
    u32 flags;
    u8 pad20[4];
    FsFileState *head;
} FsArchiveState;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern void FSi_ReleaseCommand(FsFileState *, u32);
extern u32 FSi_NextCommand(FsArchiveState *);
extern void FSi_ExecuteAsyncCommand(u32);

static inline BOOL has(u32 v, u32 m)
{
    switch (v & m) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

void FS_NotifyArchiveAsyncEnd(FsArchiveState *archive, u32 result)
{
    u32 nextFile;
    if (has(archive->flags, 0x100)) {
        FsFileState *headFile = archive->head;
        archive->flags &= ~0x100;
        FSi_ReleaseCommand(headFile, result);
        nextFile = FSi_NextCommand(archive);
        if (nextFile == 0) {
            return;
        }
        FSi_ExecuteAsyncCommand(nextFile);
        return;
    } else {
        FsFileState *headFile = archive->head;
        u32 irq = OS_DisableInterrupts();
        headFile->result = result;
        archive->flags &= ~0x200;
        OS_WakeupThread(archive->asyncEndQueue);
        OS_RestoreInterrupts(irq);
    }
}
