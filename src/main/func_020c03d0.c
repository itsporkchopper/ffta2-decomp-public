#include "types.h"

typedef struct { u8 pad[0x24]; s32 f24; } G;
extern G *data_02131168;
extern s32 func_020b4e18(void *, s32);
extern u32 func_02011d18(s32);

s32 func_020c03d0(void **a)
{
    G *g = data_02131168;
    void *p = *a;
    u32 x, y;
    x = func_02011d18(g->f24 - func_020b4e18(p, 0x1d));
    y = func_02011d18(g->f24 - func_020b4e18(p, 0x1d));
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}
