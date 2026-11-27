#include "types.h"
typedef struct { u8 pad[0x10]; void *f10; } E;
typedef struct {
    u8 pad[0x3dc0];
    s32 f3dc0; E *f3dc4; u32 f3dc8; u32 f3dcc; void *f3dd0; void *f3dd4;
} C;
extern void Mem_Free(void *p);
extern E *List_Remove(E *a, E *b);
extern void SpriteResource_ReleaseAnimation(void *p, s32 v);
extern void SpriteResource_FreeReadRequests(void *p);
void SpriteResource_FreeCache(C *p)
{
    E *e;
    s32 v;
    Mem_Free(p->f3dd4);
    for (;;) {
        e = p->f3dc4;
        if (e == 0) break;
        p->f3dc4 = List_Remove(e, e);
        Mem_Free(e->f10);
    }
    goto c2;
b2:
    SpriteResource_ReleaseAnimation(p, v);
c2:
    v = p->f3dc0;
    if (v != 0) goto b2;
    SpriteResource_FreeReadRequests(p->f3dd0);
}
