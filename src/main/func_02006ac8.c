#include "types.h"

extern void func_02006b00(void);
extern s32 func_0200694c(u32, u32, void (*)(void));

s32 func_02006ac8(u32 a)
{
    return func_0200694c(a, 0x27fffe0, func_02006b00);
}
