#include "types.h"
extern s32 func_020a2690(s32 a);
extern s32 func_020a25e8(s32 a);
s32 func_0203da58(s32 a)
{
    s32 r = func_020a2690(a);
    if (r != -1) return r;
    return func_020a25e8(a);
}
