#include "types.h"

typedef struct { u8 pad[4]; u8 b4; } E;

s32 func_02097a0c(E **a, E **b)
{
    return (*a)->b4 - (*b)->b4;
}
