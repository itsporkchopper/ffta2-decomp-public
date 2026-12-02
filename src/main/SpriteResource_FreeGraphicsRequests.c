#include "types.h"
typedef struct N { struct N *next; u8 pad[0x10]; u32 f14; } N;
extern void FileEntry_Close(u32 slot);
extern void Mem_Free(void *ptr);
void SpriteResource_FreeGraphicsRequests(N *p)
{
    N *n;
    goto cond;
body:
    {
        n = p->next;
        if (p->f14 != 0) FileEntry_Close(p->f14);
        Mem_Free(p);
        p = n;
    }
cond:
    if (p != 0) goto body;
}
