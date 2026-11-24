#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de40[];
extern void func_02041584(s32);
s32 func_020d9f58(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de40, &a);
    func_02041584(a);
    return 2;
}
