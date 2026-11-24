#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de24[];
extern void func_020d3a2c(s32);
s32 func_020d9e40(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de24, &a);
    func_020d3a2c(a);
    return 2;
}
