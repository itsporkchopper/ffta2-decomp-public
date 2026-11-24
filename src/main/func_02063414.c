#include "types.h"
extern BOOL func_02063448(u32 o);
extern s32 Unit_TestFlag(u32 o, s32 k);
BOOL func_02063414(u32 a, u32 b)
{
    if (func_02063448(a)) return 1;
    return Unit_TestFlag(b, 0xe) == 0;
}
