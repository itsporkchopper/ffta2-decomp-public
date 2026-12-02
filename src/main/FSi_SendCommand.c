#include "types.h"
typedef struct FsArchiveState FsArchiveState;
typedef struct FsFileState FsFileState;
struct FsFileState { FsFileState *prev; FsFileState *next; FsArchiveState *archive; u32 flags; u32 command; u32 result; u8 waitQueue[1]; };
struct FsArchiveState { u8 pad0[0x1c]; u32 flags; u8 pad20[0x34]; s32 (*archiveProc)(FsFileState *, u32); u32 procCommandMask; };
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void FSi_ReleaseCommand(FsFileState *, s32);
extern s32 FSi_ExecuteSyncCommand(FsFileState *);
extern void FSi_ExecuteAsyncCommand(FsFileState *);
static inline BOOL fa(FsFileState *o, u32 m) { switch (((volatile FsFileState *)o)->flags & m) { default: return 1; case 0: return 0; } }
static inline BOOL fb(FsArchiveState *p, u32 m) { switch (((volatile FsArchiveState *)p)->flags & m) { default: return 1; case 0: return 0; } }
s32 FSi_SendCommand(FsFileState *file, u32 command) {
    FsArchiveState *archive = file->archive;
    u32 commandBit;
    u32 irq;
    FsFileState *lastNode;
    FsFileState *prev;
    FsFileState *next;
    FsFileState *nextNode;
    BOOL c;
    commandBit = 1 << command;
    file->command = command;
    file->result = 2;
    file->flags |= 1;
    irq = OS_DisableInterrupts();
    if (archive->flags & 0x80) {
        FSi_ReleaseCommand(file, 3);
        OS_RestoreInterrupts(irq);
        return 0;
    }
    if (commandBit & 0x1fc) file->flags |= 4;
    lastNode = (FsFileState *)((u8 *)archive + 0x20);
    prev = file->prev;
    next = file->next;
    if (prev != 0) prev->next = next;
    if (next != 0) next->prev = prev;
    nextNode = lastNode->next;
    if (nextNode != 0) {
        do {
            lastNode = nextNode;
            nextNode = nextNode->next;
        } while (nextNode != 0);
    }
    lastNode->next = file;
    file->prev = lastNode;
    file->next = 0;
    c = 0;
    if (archive->flags & 8) c = 1;
    if (c || fb(archive, 0x10)) goto locked;
    archive->flags |= 0x10;
    OS_RestoreInterrupts(irq);
    if (archive->procCommandMask & 0x200) archive->archiveProc(file, 9);
    irq = OS_DisableInterrupts();
    file->flags |= 0x40;
    if (!fa(file, 4)) {
        OS_RestoreInterrupts(irq);
        FSi_ExecuteAsyncCommand(file);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    goto done;
locked:
    if (!fa(file, 4)) {
        OS_RestoreInterrupts(irq);
        return 1;
    }
    do {
        OS_SleepThread(file->waitQueue);
    } while (!(((volatile FsFileState *)file)->flags & 0x40));
    OS_RestoreInterrupts(irq);
done:
    return FSi_ExecuteSyncCommand(file);
}
