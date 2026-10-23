#include "types.h"

typedef struct { u8 pad[0x10]; u16 h10; } G;
extern G data_02129a74;
typedef struct { u8 pad[6]; u16 h6; } A;

s32 func_0207ba38(A *a, A *b)
{
    u16 y = b->h6;
    u16 x = a->h6;
    if (x == y) return 0;
    if (x == data_02129a74.h10) return -1;
    if (y == data_02129a74.h10) return 1;
    return 0;
}
