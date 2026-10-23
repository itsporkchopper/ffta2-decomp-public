#include "types.h"
extern s32 func_020f151c(void);
s32 func_02113ab0(s32 a)
{
    if (func_020f151c() <= 0) a = -1;
    return a;
}
