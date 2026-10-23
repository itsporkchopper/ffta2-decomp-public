#include "types.h"

extern s32 func_020b59a8(s32 a, s32 b, s32 c);

BOOL func_020967b0(s32 a)
{
    if (a == 0) {
        return 1;
    }
    return func_020b59a8(0, a, 0x8c) != 0;
}
