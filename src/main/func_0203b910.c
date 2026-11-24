#include "types.h"
extern const char data_0211c004[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 func_0203b910(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c004, &a);
    return 2;
}
