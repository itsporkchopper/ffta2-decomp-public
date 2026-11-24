#include "types.h"
typedef struct N { struct N *next; u8 pad[4]; s32 f8; u32 fc; void *f10; } N;
typedef struct { u8 pad[0x3dc4]; N *f3dc4; } C;
extern N *List_Remove(N *l, N *n);
extern void Mem_Free(void *p);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
static inline BOOL fl(u32 v)
{
    switch (v & 0x80000000) { default: return 1; case 0: return 0; }
}
void SpriteResource_PurgeUnusedGraphics(C *c)
{
    N *p = c->f3dc4;
    N *n;
    goto cond;
body:
    n = p->next;
    if (fl(p->fc) && p->f8 <= 0) {
        c->f3dc4 = List_Remove(c->f3dc4, p);
        Mem_Free(p->f10);
        MI_CpuFill8(p, 0, 0x18);
    }
    p = n;
cond:
    if (p != 0) goto body;
}
