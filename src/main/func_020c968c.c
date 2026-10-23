#include "types.h"

extern s32 func_020c95d4(void *, s32, s32, s32);

s32 func_020c968c(void *a, s32 b, s32 c)
{
    return func_020c95d4(a, b + 1, 0, c);
}
