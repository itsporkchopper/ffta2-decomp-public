#include "types.h"
extern s32 func_02062140(u32 a);
extern u32 func_020b4e18(u32 a, u32 b);
s32 func_020669e4(u32 *pa, u32 *pb)
{
    u32 a = *pa;
    u32 b = *pb;
    if (func_02062140(a) == 0 && func_02062140(b) == 0)
        return 0;
    if (func_02062140(a) != 0 && func_02062140(b) == 0)
        return -1;
    if (func_02062140(a) == 0 && func_02062140(b) != 0)
        return 1;
    if (func_020b4e18(a, 0xe) > func_020b4e18(b, 0xe))
        return -1;
    return func_020b4e18(a, 0xe) < func_020b4e18(b, 0xe) ? 1 : 0;
}
