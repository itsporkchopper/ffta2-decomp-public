#include "types.h"

extern void *List_Prepend(void *p);

typedef struct {
    u8 pad[0x5fa4];
    void *fa4;
} G;

void func_0203e0e0(G *g)
{
    g->fa4 = List_Prepend(g->fa4);
}
