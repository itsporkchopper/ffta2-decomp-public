#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G data_0212ee2c;
extern void func_0201dd54(void *);

void func_02089308(s32 m)
{
    G *g = &data_0212ee2c;
    s32 i;
    if (m == 3) {
        i = 0;
        goto cond;
    body:
        if (g->p[i] != 0) func_0201dd54(g->p[i]);
        i++;
    cond:
        if (i < 0x18) goto body;
    } else if (m == 2) {
        if (g->p[0] != 0) func_0201dd54(g->p[0]);
    }
}
