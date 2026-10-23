#include "types.h"

extern void *func_020415d8(void *p);

typedef struct {
    u8 pad[0x5fa4];
    void *fa4;
} G;

void func_0203e0e0(G *g)
{
    g->fa4 = func_020415d8(g->fa4);
}
