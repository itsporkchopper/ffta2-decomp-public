#include "types.h"

extern s32 func_0201f134(s32, s32, s32, s32);

s32 func_020860b8(s32 a, s32 n)
{
    return func_0201f134(a, n >= 0 ? n : -n, 6, 0);
}
