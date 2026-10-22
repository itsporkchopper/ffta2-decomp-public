#include "types.h"

extern u32 func_0200e86c(u32, u32, u32, u32);

u32 func_0200e940(u32 a)
{
    if (a != 1) {
        a = 0;
    }
    return func_0200e86c(a, 0, 0, 1);
}
