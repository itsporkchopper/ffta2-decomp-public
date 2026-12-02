#include "types.h"
typedef struct FsArchiveNode FsArchiveNode;
struct FsArchiveNode { u32 packedName; FsArchiveNode *next; };
extern FsArchiveNode *gFsArchiveState;
extern u32 FSi_GetPackedName(void *, u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
FsArchiveNode *FS_FindArchive(void *name, u32 nameLength) {
    u32 packedName = FSi_GetPackedName(name, nameLength);
    u32 irq = OS_DisableInterrupts();
    FsArchiveNode *archive = gFsArchiveState;
    while (archive != 0 && archive->packedName != packedName) archive = archive->next;
    OS_RestoreInterrupts(irq);
    return archive;
}
