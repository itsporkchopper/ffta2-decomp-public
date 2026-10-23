#include "types.h"

extern s32 func_020b27f8(s32 a, s32 b);

s32 func_020b31e8(s32 a, s32 *p)
{
    if (*p == 1) {
        return 0;
    }
    return func_020b27f8(a, 0);
}
