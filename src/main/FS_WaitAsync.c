#include "types.h"

typedef struct FsFileState {
    u8 pad0[0xc];
    u32 flags;
    u32 f10;
    u32 result;
    u8 waitQueue[4];
} FsFileState;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern BOOL FSi_ExecuteSyncCommand(FsFileState *);

static inline BOOL has(u32 v, u32 m)
{
    switch (v & m) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

BOOL FS_WaitAsync(FsFileState *file)
{
    u32 irq;
    u32 executeHere = 0;
    irq = OS_DisableInterrupts();

    if (has(file->flags, 1)) {
        executeHere = (((volatile FsFileState *)file)->flags & 0x44) == 0;
        if (executeHere) {
            file->flags |= 4;
            do {
                OS_SleepThread(file->waitQueue);
            } while (!(file->flags & 0x40));
        } else {
            do {
                OS_SleepThread(file->waitQueue);
            } while (has(file->flags, 1));
        }
    }
    OS_RestoreInterrupts(irq);
    if (executeHere) {
        return FSi_ExecuteSyncCommand(file);
    }
    return file->result == 0;
}
