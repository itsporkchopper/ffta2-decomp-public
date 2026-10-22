#include "types.h"

extern s32 func_0201d5b8(s32 *p);

void func_0201d590(s32 *p, s32 a, s32 b)
{
    p[0] = func_0201d5b8(p);
    p[1] = a;
    p[3] = b;
    p[2] = 0;
}
