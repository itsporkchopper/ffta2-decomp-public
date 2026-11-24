#include "types.h"

typedef struct O {
    u32 f0;
    struct O *next;
    struct O *prev;
    u32 fc;
    u8 pad10[0xc];
    u32 flags;
} O;

typedef struct {
    O *head;
    O *tail;
    u16 f8;
    u16 fa;
    u32 fc;
} G;

extern G gFsArchiveState;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern s32 FS_FindArchive(u32, u32);
extern u32 FSi_GetPackedName(u32, u32);

BOOL FS_RegisterArchiveName(O *o, u32 a, u32 b)
{
    BOOL r = 0;
    u32 s = OS_DisableInterrupts();

    if (FS_FindArchive(a, b) == 0) {
        O *p = gFsArchiveState.head;
        if (p == 0) {
            gFsArchiveState.head = o;
            gFsArchiveState.tail = o;
            gFsArchiveState.fc = 0;
            gFsArchiveState.fa = 0;
            gFsArchiveState.f8 = 0;
        } else {
            O *n = p->next;
            if (n != 0) {
                do {
                    p = n;
                    n = n->next;
                } while (n != 0);
            }
            p->next = o;
            o->prev = p;
        }
        o->f0 = FSi_GetPackedName(a, b);
        r = 1;
        o->flags |= 1;
    }
    OS_RestoreInterrupts(s);
    return r;
}
