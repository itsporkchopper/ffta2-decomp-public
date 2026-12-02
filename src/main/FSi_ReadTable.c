#include "types.h"
typedef struct FsArchiveState FsArchiveState;
struct FsArchiveState { u8 pad0[0xc]; u8 asyncEndQueue[0x10]; u32 flags; u32 pad20; struct { u8 pad[0x14]; s32 res; } *head; u8 pad28[0x28]; s32 (*tableReadFunc)(FsArchiveState *, u32, u32, u32); };
typedef struct { FsArchiveState *archive; u32 pos; } FsTableCursor;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
static inline BOOL fb(FsArchiveState *p) { switch (p->flags & 0x200) { default: return 1; case 0: return 0; } }
s32 FSi_ReadTable(FsTableCursor *cursor, u32 destination, u32 length) {
    FsArchiveState *archive = cursor->archive;
    s32 result;
    archive->flags |= 0x200;
    result = archive->tableReadFunc(archive, destination, cursor->pos, length);
    switch (result) {
    case 0:
    case 1:
        archive->flags &= ~0x200;
        break;
    case 6: {
        u32 irq = OS_DisableInterrupts();
        if (fb(archive)) {
            do {
                OS_SleepThread(archive->asyncEndQueue);
            } while (fb(archive));
        }
        OS_RestoreInterrupts(irq);
        result = archive->head->res;
        break;
    }
    default:
        break;
    }
    cursor->pos += length;
    return result;
}
