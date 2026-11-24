#include "types.h"

extern void SpriteAnim_Update(void *g, void *n);
extern void *List_Remove(void *p, void *n);
extern void *List_Append(void *p, void *n);

typedef struct N {
    struct N *next;
} N;

typedef struct {
    u8 pad[0x5fa4];
    N *fa4;
    u32 fa8;
} G;

void SpriteAnim_UpdateAll(G *g)
{
    N *n;
    if (g->fa8 & 1) return;
    n = g->fa4;
    goto c;
b:
    SpriteAnim_Update(g, n);
    n = n->next;
c:
    if (n != 0) goto b;
    n = g->fa4;
    if (n == 0) return;
    g->fa4 = List_Remove(n, n);
    g->fa4 = List_Append(g->fa4, n);
}
