#include "types.h"

extern void SpriteAnim_QueueAllTextureUploads(void *p);
extern void func_0203dc10(void *p);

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
    func_0203dc10(n);
    n = n->next;
c:
    if (n != 0) goto b;
}
