#include "types.h"
typedef struct N N;
struct N { u32 key; N *next; };
extern N *gFsArchiveState;
extern u32 FSi_GetPackedName(void *, u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
N *FS_FindArchive(void *a, u32 b) {
    u32 key = FSi_GetPackedName(a, b);
    u32 irq = OS_DisableInterrupts();
    N *n = gFsArchiveState;
    while (n != 0 && n->key != key) n = n->next;
    OS_RestoreInterrupts(irq);
    return n;
}
