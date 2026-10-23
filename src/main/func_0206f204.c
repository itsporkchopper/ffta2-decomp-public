#include "types.h"
extern u16 func_0206f1a0(s32 a);
BOOL func_0206f204(s32 a, s32 b)
{
    s32 v;
    if (b >= 100) return 1;
    if (b <= 0) return 0;
    v = func_0206f1a0(a);
    return v % 10000 <= b * 100;
}
