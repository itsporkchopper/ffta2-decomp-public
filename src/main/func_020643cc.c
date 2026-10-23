#include "types.h"
extern u8 *func_0205d828(u32);
extern u32 func_020643b8(u8 *);
u32 func_020643cc(u32 a)
{
    u8 *r = func_0205d828(a);
    if (r == 0) return 1;
    return func_020643b8(r);
}
