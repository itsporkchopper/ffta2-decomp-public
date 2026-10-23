#include "types.h"
extern s32 func_020a2a14(s32);
BOOL func_020f8cd8(void)
{
    s32 a = func_020a2a14(1);
    s32 b = func_020a2a14(2);
    return a * b != 0;
}
