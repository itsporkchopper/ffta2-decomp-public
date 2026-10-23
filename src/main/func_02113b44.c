#include "types.h"
extern u32 func_02113b0c(u32 a, s32 b);
s32 func_02113b44(u32 a)
{
    return func_02113b0c(a & 0xff, 0) != 0;
}
