#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de74[];
extern void func_02029cf8(u32, s32, s32);
s32 func_020da22c(void *s)
{
    s32 y, z, x;
    ScriptVm_ReadArguments(s, data_0211de74, &x, &y, &z);
    func_02029cf8(x & 0xff, (s8)y, (s8)z);
    return 2;
}
