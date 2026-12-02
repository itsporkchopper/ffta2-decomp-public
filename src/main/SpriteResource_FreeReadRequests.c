#include "types.h"
typedef struct N { struct N *next; u8 pad[0x10]; u32 f14; void *f18; } N;
extern void FileEntry_Close(u32 slot);
extern void Mem_Free(void *ptr);
extern void SpriteResource_FreeGraphicsRequests(void *p);
void SpriteResource_FreeReadRequests(N *p)
{
    N *n;
    goto cond;
body:
    {
        n = p->next;
        if (p->f14 != 0) FileEntry_Close(p->f14);
        SpriteResource_FreeGraphicsRequests(p->f18);
        Mem_Free(p);
        p = n;
    }
cond:
    if (p != 0) goto body;
}
