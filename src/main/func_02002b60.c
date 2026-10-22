#include "types.h"

extern void func_02002c5c(s32, s32);
extern s32 func_02002bc8(void);

s32 func_02002b60(s32 a, s32 b)
{
    func_02002c5c(a, b);
    return func_02002bc8();
}
