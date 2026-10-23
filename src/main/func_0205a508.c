#include "types.h"
extern s32 func_0204820c(u16 v);
extern u16 func_0205a4e8(s32 v);
void func_0205a508(s32 a, s32 b, s32 c, s32 *r, s32 *g, s32 *bl)
{
    s32 s = func_0204820c((u16)(*r | (*g << 5) | (*bl << 10)));
    *r = func_0205a4e8((s * a) >> 5);
    *g = func_0205a4e8((s * b) >> 5);
    *bl = func_0205a4e8((s * c) >> 5);
}
