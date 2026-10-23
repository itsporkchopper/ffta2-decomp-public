#include "types.h"
typedef struct { u16 h0; u16 h2; } P;
s32 func_020c89b4(P *a, P *b)
{
    u32 y = b->h2;
    u32 x = a->h2;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}
