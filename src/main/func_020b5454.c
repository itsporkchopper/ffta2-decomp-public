#include "types.h"

typedef struct E {
    u8 pad[4];
    u8 f4;
} E;

s32 func_020b5454(E **a, E **b)
{
    return (*a)->f4 - (*b)->f4;
}
