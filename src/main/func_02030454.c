#include "types.h"
extern s32 func_021144c8(s32 a, s32 b);
extern s32 func_0201f188(s32 a);
s32 func_02030454(s32 n)
{
    s32 r;
    r = func_021144c8(0, n);
    if (r != 0) return r;
    r = func_021144c8(3, n);
    if (r != 0) return r;
    r = func_021144c8(1, n);
    if (r != 0) return r;
    r = func_021144c8(2, n);
    if (r != 0) return r;
    return func_0201f188(n);
}
