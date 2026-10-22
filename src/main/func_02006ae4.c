#include "types.h"

extern void func_02006b18(void);
extern s32 func_020069d0(u32, u32, void (*)(void));

s32 func_02006ae4(u32 a)
{
    return func_020069d0(a, 0x27fffe0, func_02006b18);
}
