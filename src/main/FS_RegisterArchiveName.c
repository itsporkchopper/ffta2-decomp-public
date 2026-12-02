#include "types.h"

typedef struct FsArchiveState {
    u32 packedName;
    struct FsArchiveState *next;
    struct FsArchiveState *prev;
    u32 fc;
    u8 pad10[0xc];
    u32 flags;
} FsArchiveState;

typedef struct {
    FsArchiveState *head;
    FsArchiveState *tail;
    u16 f8;
    u16 fa;
    u32 fc;
} FsArchiveList;

extern FsArchiveList gFsArchiveState;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern s32 FS_FindArchive(u32, u32);
extern u32 FSi_GetPackedName(u32, u32);

BOOL FS_RegisterArchiveName(FsArchiveState *archive, u32 name, u32 nameLength)
{
    BOOL registered = 0;
    u32 irq = OS_DisableInterrupts();

    if (FS_FindArchive(name, nameLength) == 0) {
        FsArchiveState *lastArchive = gFsArchiveState.head;
        if (lastArchive == 0) {
            gFsArchiveState.head = archive;
            gFsArchiveState.tail = archive;
            gFsArchiveState.fc = 0;
            gFsArchiveState.fa = 0;
            gFsArchiveState.f8 = 0;
        } else {
            FsArchiveState *nextArchive = lastArchive->next;
            if (nextArchive != 0) {
                do {
                    lastArchive = nextArchive;
                    nextArchive = nextArchive->next;
                } while (nextArchive != 0);
            }
            lastArchive->next = archive;
            archive->prev = lastArchive;
        }
        archive->packedName = FSi_GetPackedName(name, nameLength);
        registered = 1;
        archive->flags |= 1;
    }
    OS_RestoreInterrupts(irq);
    return registered;
}
