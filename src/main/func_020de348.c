#include "types.h"

extern s32 func_020e5db4(void *p);

s32 func_020de348(void *p)
{
    if (p == 0) return 0;
    switch (func_020e5db4(p)) {
    case 0:
    case 1:
    case 6:
        return 1;
    default:
        return 0;
    }
}
