#include "types.h"
extern s32 func_02098f2c(u32);
s32 func_0209d754(u32 *o, void *p)
{
    if (func_02098f2c(0) != 0) {
        o[2] = 1;
        return 0x12;
    }
    return 0x10;
}
