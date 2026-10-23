#include "types.h"
extern s32 func_020a2458(s32 a);
extern s32 func_020a23b8(s32 a);
s32 func_0203da34(s32 a)
{
    s32 r = func_020a2458(a);
    if (r != -1) return r;
    return func_020a23b8(a);
}
