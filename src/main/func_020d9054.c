#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd44[];
s32 func_020d9054(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211dd44, &a);
    return 2;
}
