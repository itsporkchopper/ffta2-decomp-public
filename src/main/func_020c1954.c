#include "types.h"
extern const char data_0211d3e8[];
extern void *data_02131168;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void func_020c7448(void *, s32);
s32 func_020c1954(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211d3e8, &a);
    func_020c7448(data_02131168, a);
    return 2;
}
