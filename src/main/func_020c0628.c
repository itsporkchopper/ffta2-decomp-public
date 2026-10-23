#include "types.h"
typedef struct { u8 a, b, c, d; } E;
typedef struct { u8 pad[0x1100c]; E e[1]; } G;
extern G *data_02131168;
extern s32 func_020c0570(u16 *a, u16 *b);
extern s32 func_020c0494(u16 *a, u16 *b);
extern s32 func_020c08a0(u16 *a, u16 *b);
s32 func_020c0628(u16 *a, u16 *b)
{
    G *g = data_02131168;
    E *x = &g->e[*a];
    E *y = &g->e[*b];
    s32 r;
    if (x->c > y->c) return -1;
    if (x->c < y->c) return 1;
    r = func_020c0570(a, b);
    if (r != 0) return r;
    r = func_020c0494(a, b);
    if (r != 0) return r;
    return func_020c08a0(a, b);
}
