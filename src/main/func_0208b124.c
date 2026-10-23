#include "types.h"
typedef struct { u32 a, b, c; } C;
typedef struct { u8 pad[8]; u8 w, h; u16 p2; C c[1]; } G;
C *func_0208b124(G *g, u32 x, u32 y)
{
    if (x >= g->w) return 0;
    if (y >= g->h) return 0;
    return &g->c[x + g->w * y];
}
