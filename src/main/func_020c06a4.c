#include "types.h"
#pragma opt_propagation off
typedef struct { u8 a, b, c, d; } E;
typedef struct { u8 pad[0x1100c]; E e[1]; } G;
extern G *data_02131168;
extern s32 func_020c0570(u16 *a, u16 *b);
extern s32 func_020c0494(u16 *a, u16 *b);
extern s32 func_020c08a0(u16 *a, u16 *b);
s32 func_020c06a4(u16 *a, u16 *b)
{
    E *pa = &data_02131168->e[*a];
    E *pb = &data_02131168->e[*b];
    s32 r;
    if (pa->c < pb->c) return -1;
    if (pa->c > pb->c) return 1;
    r = func_020c0570(a, b);
    if (r != 0) return r;
    r = func_020c0494(a, b);
    if (r != 0) return r;
    return func_020c08a0(a, b);
}
