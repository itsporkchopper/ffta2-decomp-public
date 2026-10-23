#include "types.h"
extern u16 func_0205a4e8(s32 v);
void func_0205a5d4(s32 a, s32 b, s32 c, s32 *r, s32 *g, s32 *bl)
{
    *r = func_0205a4e8(*r - a);
    *g = func_0205a4e8(*g - b);
    *bl = func_0205a4e8(*bl - c);
}
