#include "types.h"
extern const char data_0211c664[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void func_0206d598(void);
s32 func_0206b47c(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c664, &a);
    if (a != 0) func_0206d598();
    return 2;
}
