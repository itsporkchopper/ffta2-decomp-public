#include "types.h"

extern void *List_Remove(void *p, void *n);
extern void SpriteAnim_ReleaseLayer(void *g, void *n, s32 i);
extern void MI_CpuFill8(void *p, u32 v, u32 n);

typedef struct {
    u8 pad[0x5fa4];
    void *fa4;
} G;

typedef struct {
    u8 pad[8];
    s32 f8;
} N;

void SpriteAnim_Release(G *g, N *n)
{
    s32 i;
    n->f8 = n->f8 - 1;
    if (n->f8 > 0) return;
    g->fa4 = List_Remove(g->fa4, n);
    i = 0;
    goto c;
b:
    SpriteAnim_ReleaseLayer(g, n, i);
    i++;
c:
    if (i < 4) goto b;
    MI_CpuFill8(n, 0, 0x154);
}
