#include "types.h"

extern void SpriteAnim_QueueTextureUploads(void *p);

typedef struct N {
    struct N *next;
} N;

typedef struct {
    u8 pad[0x5fa4];
    N *fa4;
} G;

u32 SpriteAnim_QueueAllTextureUploads(G *g)
{
    N *n = g->fa4;
    goto c;
b:
    SpriteAnim_QueueTextureUploads(n);
    n = n->next;
c:
    if (n != 0) goto b;
    return 1;
}
