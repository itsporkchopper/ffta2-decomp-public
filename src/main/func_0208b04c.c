#include "types.h"
extern s32 func_020901dc(s32, s32);
extern u32 func_02090298(s32, s32);
BOOL func_0208b04c(s32 a, s32 b)
{
    if (func_020901dc(a, b) == 0) return 0;
    if ((func_02090298(a, b) & 8) == 0) return 1;
    return 0;
}
