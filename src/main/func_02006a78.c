#include "types.h"

extern void func_02006a98(void);
extern s32 func_020069e0(u32, u32, void (*)(void), u32);

s32 func_02006a78(u32 a)
{
    return func_020069e0(a, 0x27fffe8, func_02006a98, 1);
}
