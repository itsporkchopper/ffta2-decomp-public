#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G data_0212ee2c;
extern void func_0201dcf4(void *);

void func_02089214(s32 m)
{
    G *g = &data_0212ee2c;
    if (m == 0) {
    if (g->p[8] != 0) func_0201dcf4(g->p[8]);
    if (g->p[10] != 0) func_0201dcf4(g->p[10]);
    } else if (m == 1) {
    if (g->p[0] != 0) func_0201dcf4(g->p[0]);
    if (g->p[1] != 0) func_0201dcf4(g->p[1]);
    if (g->p[2] != 0) func_0201dcf4(g->p[2]);
    if (g->p[3] != 0) func_0201dcf4(g->p[3]);
    if (g->p[4] != 0) func_0201dcf4(g->p[4]);
    if (g->p[5] != 0) func_0201dcf4(g->p[5]);
    if (g->p[7] != 0) func_0201dcf4(g->p[7]);
    if (g->p[8] != 0) func_0201dcf4(g->p[8]);
    if (g->p[10] != 0) func_0201dcf4(g->p[10]);
    if (g->p[15] != 0) func_0201dcf4(g->p[15]);
    if (g->p[16] != 0) func_0201dcf4(g->p[16]);
    }
}
