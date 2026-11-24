#include "types.h"
extern const char data_0211c680[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void func_0206bcec(s32, s32);
s32 func_0206be74(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c680, &a);
    func_0206bcec(a, 0);
    return 2;
}
