#include "types.h"

extern void func_02006ab0(void);
extern s32 func_0200695c(u32, u32, void (*)(void), u32);

s32 func_02006a4c(u32 a)
{
    return func_0200695c(a, 0x27fffe8, func_02006ab0, 1);
}
