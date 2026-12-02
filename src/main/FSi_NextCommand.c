#include "types.h"
typedef struct FsArchiveState FsArchiveState;
typedef struct FsFileState FsFileState;
struct FsFileState { u8 pad0[4]; FsFileState *next; FsArchiveState *archive; u32 flags; u8 pad10[8]; u8 waitQueue[0x30]; };
struct FsArchiveState { u8 pad0[0x14]; u8 waitQueue[8]; u32 flags; u8 pad20[4]; FsFileState *head; u8 pad28[0x2c]; s32 (*archiveProc)(FsFileState *, u32); u32 procCommandMask; };
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern void FS_InitFile(FsFileState *);
extern void FSi_ReleaseCommand(FsFileState *, s32);
static inline BOOL f1(FsArchiveState *archive, u32 flagMask) { switch (((volatile FsArchiveState *)archive)->flags & flagMask) { default: return 1; case 0: return 0; } }
static inline BOOL f2(FsFileState *file, u32 flagMask) { switch (((volatile FsFileState *)file)->flags & flagMask) { default: return 1; case 0: return 0; } }
FsFileState *FSi_NextCommand(FsArchiveState *archive) {
    u32 irq;
    FsFileState *file;
    FsFileState *n;
    irq = OS_DisableInterrupts();
    if (f1(archive, 0x20)) {
        archive->flags &= ~0x20;
        file = archive->head;
        if (file != 0) {
            do {
                n = file->next;
                if (f2(file, 2)) {
                    if (archive->head == file) archive->head = n;
                    FSi_ReleaseCommand(file, 3);
                    if (n == 0) n = archive->head;
                }
                file = n;
            } while (n != 0);
        }
    }
    if (!f1(archive, 0x40) && !f1(archive, 8) && (n = archive->head) != 0) {
        BOOL needsLock = !f1(archive, 0x10);
        if (needsLock) archive->flags |= 0x10;
        OS_RestoreInterrupts(irq);
        if (needsLock && (archive->procCommandMask & 0x200)) archive->archiveProc(n, 9);
        irq = OS_DisableInterrupts();
        n->flags |= 0x40;
        if (f2(n, 4)) {
            OS_WakeupThread(n->waitQueue);
            OS_RestoreInterrupts(irq);
            return 0;
        }
        OS_RestoreInterrupts(irq);
        return n;
    }
    if (f1(archive, 0x10)) {
        archive->flags &= ~0x10;
        if (archive->procCommandMask & 0x400) {
            FsFileState dummyFile;
            FS_InitFile(&dummyFile);
            dummyFile.archive = archive;
            archive->archiveProc(&dummyFile, 10);
        }
    }
    if (f1(archive, 0x40)) {
        archive->flags = (archive->flags & ~0x40) | 8;
        OS_WakeupThread(archive->waitQueue);
    }
    OS_RestoreInterrupts(irq);
    return 0;
}
