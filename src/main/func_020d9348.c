#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd8c[];
extern void func_02027e44(s32);
s32 func_020d9348(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211dd8c, &a);
    func_02027e44(a);
    return 2;
}
