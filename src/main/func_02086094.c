#include "types.h"

extern s32 func_0201f134(s32, s32, s32, s32);

s32 func_02086094(s32 a, s32 n)
{
    s32 f;
    if (n >= 0) f = 1; else f = 0;
    return func_0201f134(a, n >= 0 ? n : -n, 6, f);
}
