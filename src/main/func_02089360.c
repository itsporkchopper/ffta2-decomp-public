#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G data_0212ee2c;
extern void *func_0201db30(s32, void *, s32, s32);
extern void func_020a0534(void);
extern void func_020a0648(void);

void func_02089360(void)
{
    G *g = &data_0212ee2c;
    if (g->p[0xf] == 0) {
        g->p[0xf] = func_0201db30(6, func_020a0534, 0, 0xac);
    }
    if (g->p[0x10] == 0) {
        g->p[0x10] = func_0201db30(6, func_020a0648, 0, 0xb6);
    }
}
