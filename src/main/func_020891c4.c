#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G data_0212ee2c;
extern void func_0201dcf4(void *);

void func_020891c4(void)
{
    G *g = &data_0212ee2c;
    if (g->p[0] != 0) func_0201dcf4(g->p[0]);
    if (g->p[1] != 0) func_0201dcf4(g->p[1]);
    if (g->p[2] != 0) func_0201dcf4(g->p[2]);
    if (g->p[3] != 0) func_0201dcf4(g->p[3]);
}
