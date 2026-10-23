#include "types.h"

extern s32 func_0201f134(s32, s32, s32, s32);

s32 func_02086094(s32 a, s32 n)
{
    s32 f;
    s32 m = n;
    f = n < 0 ? 0 : (m = n, 1);
    if (m < 0) m = -m;
    return func_0201f134(a, m, 6, f);
}
