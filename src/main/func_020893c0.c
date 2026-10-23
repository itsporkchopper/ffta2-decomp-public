#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G data_0212ee2c;
extern void func_0201dcb8(void *);

void func_020893c0(void)
{
    G *g = &data_0212ee2c;
    if (g->p[0xf] != 0) {
        func_0201dcb8(g->p[0xf]);
        g->p[0xf] = 0;
    }
    if (g->p[0x10] != 0) {
        func_0201dcb8(g->p[0x10]);
        g->p[0x10] = 0;
    }
}
