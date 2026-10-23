#include "types.h"
typedef struct { u8 a, b, c, d; } E;
typedef struct { u8 pad[0x1100c]; E e[1]; } G;
extern G *data_02131168;
extern s32 func_020c08a0(u16 *a, u16 *b);
s32 func_020c0450(u16 *a, u16 *b)
{
    G *g = data_02131168;
    E *t = g->e;
    if (t[*b].a > t[*a].a) return -1;
    if (t[*b].a < t[*a].a) return 1;
    return func_020c08a0(a, b);
}
