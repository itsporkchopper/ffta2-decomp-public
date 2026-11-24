#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de3c[];
extern void func_020423a0(s32);
s32 func_020d9f34(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de3c, &a);
    func_020423a0(a);
    return 2;
}
