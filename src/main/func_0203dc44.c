#include "types.h"

extern void SpriteAnim_QueueAllTextureUploads(void *p);
extern void SpriteAnim_InvalidatePaletteUploads(void *p);

typedef struct N {
    struct N *next;
} N;

typedef struct {
    u8 pad[0x5fa4];
    N *fa4;
} G;

void func_0203dc44(G *g)
{
    N *n;
    SpriteAnim_QueueAllTextureUploads(g);
    n = g->fa4;
    goto c;
b:
    SpriteAnim_InvalidatePaletteUploads(n);
    n = n->next;
c:
    if (n != 0) goto b;
}
