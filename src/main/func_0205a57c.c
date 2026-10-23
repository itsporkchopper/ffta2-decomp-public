#include "types.h"
extern u16 func_0205a4e8(s32 v);
void func_0205a57c(s32 a, s32 b, s32 c, s32 *r, s32 *g, s32 *bl)
{
    *r = func_0205a4e8((*r * a) >> 5);
    *g = func_0205a4e8((*g * b) >> 5);
    *bl = func_0205a4e8((*bl * c) >> 5);
}
