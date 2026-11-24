#include "types.h"

extern void SpriteAnim_Release(void *p, void *n);
extern void Mem_Free(void *p);
extern void PaletteHeap_FreeAll(void);
extern void TextureHeap_FreeAll(void);

typedef struct {
    u8 pad[0x5fa0];
    u32 fa0;
    void *fa4;
    u32 fa8;
    u32 fac;
    u32 fb0;
} G;

u32 SpriteAnim_FreeManager(G *g)
{
    u32 r = g->fa0;
    void *n;
    goto c;
b:
    SpriteAnim_Release(g, n);
c:
    n = g->fa4;
    if (n != 0) goto b;
    if (g->fac != 0) {
        Mem_Free((void *)g->fac);
    }
    if (g->fb0 != 0) {
        Mem_Free((void *)g->fb0);
    }
    g->fac = 0;
    g->fb0 = 0;
    if ((g->fa8 & 4) == 0) {
        PaletteHeap_FreeAll();
        TextureHeap_FreeAll();
    }
    return r;
}
