#include "types.h"
typedef struct FsFileState FsFileState;
struct FsFileState { u8 pad0[8]; void *archive; u32 flags; u32 command; u8 pad14[4]; u8 waitQueue[1]; };
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern s32 FSi_TranslateCommand(FsFileState *, u32);
extern FsFileState *FSi_NextCommand(void *);
static inline BOOL fa(FsFileState *o) { switch (((volatile FsFileState *)o)->flags & 4) { default: return 1; case 0: return 0; } }
void FSi_ExecuteAsyncCommand(FsFileState *file) {
    void *archive = file->archive;
    if (file == 0) return;
    do {
        u32 irq = OS_DisableInterrupts();
        file->flags |= 0x40;
        if (fa(file)) {
            OS_WakeupThread(file->waitQueue);
            OS_RestoreInterrupts(irq);
            return;
        }
        file->flags |= 8;
        OS_RestoreInterrupts(irq);
        if (FSi_TranslateCommand(file, file->command) == 6) return;
        file = FSi_NextCommand(archive);
    } while (file != 0);
}
